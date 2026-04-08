cmake_minimum_required(VERSION 3.22)

#
# CW32F030 Demo Project - CMake Build System
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME cw32f030_demo)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# User sources
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    USER/src/main.c
    USER/src/interrupts_cw32f030.c
    USER/src/cw32f030_pwr_modes.c
    USER/src/syscalls.c
    USER/src/sysmem.c
    USER/src/ulog/ulog.c
    USER/src/ulog/ulog_port.c
    USER/src/yos/pt_module.c
    USER/src/yos/register_task.c
    USER/src/yos/pt_sem_test.c
    USER/src/yos/port/cw32f030/yos_hal_port.c
    USER/src/shell_uart_task.c
    USER/src/shell/nr_micro_shell_port.c
    USER/src/shell/nr_micro_shell_core.c
    USER/src/shell/nr_micro_shell_cmds.c
    USER/src/lwrb/lwrb.c
)

# Library sources
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    Libraries/src/system_cw32f030.c
    Libraries/src/cw32f030_rcc.c
    Libraries/src/cw32f030_gpio.c
    Libraries/src/cw32f030_flash.c
    Libraries/src/cw32f030_pwr.c
    Libraries/src/cw32f030_vc.c
    Libraries/src/cw32f030_iwdt.c
    Libraries/src/cw32f030_uart.c
    Libraries/src/cw32f030_systick.c
)

# Assembly sources
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    Startup/startup_cw32f030.s
)

# Include directories
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    USER/inc
    USER/src
    USER/src/ulog
    USER/src/yos
    USER/src/shell
    Libraries/inc
    Libraries/inc/CMSIS
)

# Compile definitions
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    CW32F030
    ULOG_ENABLED
    LWRB_DISABLE_ATOMIC
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Link libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    ${TOOLCHAIN_LINK_LIBRARIES}
)

# Post-build: Generate HEX and BIN files
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${CMAKE_PROJECT_NAME}> $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>/${CMAKE_PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary -S $<TARGET_FILE:${CMAKE_PROJECT_NAME}> $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>/${CMAKE_PROJECT_NAME}.bin
    COMMENT "Generating HEX and BIN files"
)

# Print size information
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
    COMMENT "Printing size information"
)

