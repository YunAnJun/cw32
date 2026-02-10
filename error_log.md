[main] Building folder: /home/yun-an/Project/CW32F030_demo/demo/build/Debug 
[build] Starting build
[proc] Executing command: /usr/bin/cmake --build /home/yun-an/Project/CW32F030_demo/demo/build/Debug --
[build] [1/1] Linking C executable cw32f030_demo.elf
[build] FAILED: cw32f030_demo.elf 
[build] : && /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc -mcpu=cortex-m0plus -mthumb -Wall -fdata-sections -ffunction-sections -O0 -g3 -mcpu=cortex-m0plus -mthumb -T "/home/yun-an/Project/CW32F030_demo/demo/Linker/CW32F030.ld" --specs=nano.specs -Wl,-Map=cw32f030_demo.map -Wl,--gc-sections -Wl,--print-memory-usage CMakeFiles/cw32f030_demo.dir/USER/src/main.c.obj CMakeFiles/cw32f030_demo.dir/USER/src/interrupts_cw32f030.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/system_cw32f030.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_rcc.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_gpio.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_flash.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_iwdt.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_uart.c.obj CMakeFiles/cw32f030_demo.dir/Libraries/src/cw32f030_systick.c.obj CMakeFiles/cw32f030_demo.dir/Startup/startup_cw32f030.s.obj -o cw32f030_demo.elf  -lm  -lnosys  -lc && cd /home/yun-an/Project/CW32F030_demo/demo/build/Debug && /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy -O ihex /home/yun-an/Project/CW32F030_demo/demo/build/Debug/cw32f030_demo.elf /home/yun-an/Project/CW32F030_demo/demo/build/Debug/cw32f030_demo.hex && /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy -O binary -S /home/yun-an/Project/CW32F030_demo/demo/build/Debug/cw32f030_demo.elf /home/yun-an/Project/CW32F030_demo/demo/build/Debug/cw32f030_demo.bin && cd /home/yun-an/Project/CW32F030_demo/demo/build/Debug && /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-size /home/yun-an/Project/CW32F030_demo/demo/build/Debug/cw32f030_demo.elf
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: warning: cw32f030_demo.elf has a LOAD segment with RWX permissions
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-closer.o): in function `_close_r':
[build] closer.c:(.text._close_r+0xc): undefined reference to `_close'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_close): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-closer.o)
[build] closer.c:(.text._close_r+0xc): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-lseekr.o): in function `_lseek_r':
[build] lseekr.c:(.text._lseek_r+0x10): undefined reference to `_lseek'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_lseek): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-lseekr.o)
[build] lseekr.c:(.text._lseek_r+0x10): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-readr.o): in function `_read_r':
[build] readr.c:(.text._read_r+0x10): undefined reference to `_read'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_read): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-readr.o)
[build] readr.c:(.text._read_r+0x10): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-writer.o): in function `_write_r':
[build] writer.c:(.text._write_r+0x10): undefined reference to `_write'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_write): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-writer.o)
[build] writer.c:(.text._write_r+0x10): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-fstatr.o): in function `_fstat_r':
[build] fstatr.c:(.text._fstat_r+0xe): undefined reference to `_fstat'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_fstat): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-fstatr.o)
[build] fstatr.c:(.text._fstat_r+0xe): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-isattyr.o): in function `_isatty_r':
[build] isattyr.c:(.text._isatty_r+0xc): undefined reference to `_isatty'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_isatty): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-isattyr.o)
[build] isattyr.c:(.text._isatty_r+0xc): dangerous relocation: unsupported relocation
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-sbrkr.o): in function `_sbrk_r':
[build] sbrkr.c:(.text._sbrk_r+0xc): undefined reference to `_sbrk'
[build] /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/bin/ld: (_sbrk): Unknown destination type (ARM/Thumb) in /opt/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi/bin/../lib/gcc/arm-none-eabi/15.2.1/../../../../arm-none-eabi/lib/thumb/v6-m/nofp/libc_nano.a(libc_a-sbrkr.o)
[build] sbrkr.c:(.text._sbrk_r+0xc): dangerous relocation: unsupported relocation
[build] Memory region         Used Size  Region Size  %age Used
[build]            FLASH:       14456 B        64 KB     22.06%
[build]              RAM:        2000 B         8 KB     24.41%
[build] collect2: error: ld returned 1 exit status
[build] ninja: build stopped: subcommand failed.
[proc] The command: /usr/bin/cmake --build /home/yun-an/Project/CW32F030_demo/demo/build/Debug -- exited with code: 1
[driver] Build completed: 00:00:00.175
[build] Build finished with exit code 1
