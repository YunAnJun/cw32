/**
 * @file cw32f030_pwr_modes.c
 * @brief CW32F030 低功耗模式：Sleep / DeepSleep（参照 PWR_CurrentConsumption 例程）
 *        唤醒按键：PA01（下降沿）；唤醒后恢复 HSE 8MHz + PLL 64MHz。
 */

#include "cw32f030_pwr_modes.h"
#include "cw32f030_pwr.h"
#include "cw32f030_gpio.h"
#include "cw32f030_systick.h"
#include "cw32f030_rcc.h"
#include "cw32f030_flash.h"
#include "cw32f030_vc.h"
#include "cw32f030_adc.h"
#include "system_cw32f030.h"

/* 本模块内使用的 BSP：PA01 唤醒键、PB08/PB09 可选 LED */
static void BSP_PB_Init(void);
static void LED_Init(void);
static void PWR_Error_Handler(void);

static void SYSCLKConfig_DeepSleep(void);

/**
 * @brief 进入 Sleep 模式（WFI，由 PA01 唤醒）
 */
void SleepModeTest(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    PWR_InitTypeDef PWR_InitStructure;

    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOA | RCC_AHB_PERIPH_GPIOB | RCC_AHB_PERIPH_GPIOC | RCC_AHB_PERIPH_GPIOF);
    GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Pins = GPIO_PIN_All;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOC, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOF, &GPIO_InitStructure);
    REGBITS_CLR(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOA | RCC_AHB_PERIPH_GPIOB | RCC_AHB_PERIPH_GPIOC | RCC_AHB_PERIPH_GPIOF);

    BSP_PB_Init();
    SuspendTick();
    PWR_InitStructure.PWR_Sevonpend = PWR_Sevonpend_Disable;
    PWR_InitStructure.PWR_SleepDeep = PWR_SleepDeep_Disable;
    PWR_InitStructure.PWR_SleepOnExit = PWR_SleepOnExit_Disable;
    PWR_Config(&PWR_InitStructure);
    PWR_GotoLpmMode();
    ResumeTick();
    LED_Init();
}

/**
 * @brief 进入 DeepSleep 模式（WFI，由 PA01 唤醒），唤醒后恢复 HSE 8M + PLL 64M
 */
void DeepSleepModeTest(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    PWR_InitTypeDef PWR_InitStructure;

    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOA | RCC_AHB_PERIPH_GPIOB | RCC_AHB_PERIPH_GPIOC | RCC_AHB_PERIPH_GPIOF);
    GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Pins = GPIO_PIN_All;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOC, &GPIO_InitStructure);
    GPIO_Init(CW_GPIOF, &GPIO_InitStructure);
    REGBITS_CLR(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOA | RCC_AHB_PERIPH_GPIOB | RCC_AHB_PERIPH_GPIOC | RCC_AHB_PERIPH_GPIOF);

    BSP_PB_Init();

    RCC_APBPeriphClk_Enable2(RCC_APB2_PERIPH_VC, ENABLE);
    if (VC1_GetEnableStatus() == SET) {
        while (!(VC1_GetFlagStatus(VC_FLAG_READY))) { ; }
        if (VC2_GetEnableStatus() == SET) {
            while (!(VC2_GetFlagStatus(VC_FLAG_READY))) { ; }
        }
    } else if (VC2_GetEnableStatus() == SET) {
        while (!(VC2_GetFlagStatus(VC_FLAG_READY))) { ; }
    } else {
        RCC_APBPeriphClk_Enable2(RCC_APB2_PERIPH_VC, DISABLE);
    }

    RCC_WAKEUPCLK_Config(RCC_SYSCTRL_WAKEUPCLKEN);

    PWR_InitStructure.PWR_Sevonpend = PWR_Sevonpend_Disable;
    PWR_InitStructure.PWR_SleepDeep = PWR_SleepDeep_Enable;
    PWR_InitStructure.PWR_SleepOnExit = PWR_SleepOnExit_Disable;
    PWR_Config(&PWR_InitStructure);

    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_FLASH);
    REGBITS_SET(CW_FLASH->CR1, FLASH_CR1_STANDBY_Msk);
    REGBITS_CLR(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_FLASH);

    /* 进入深度休眠前 HCLK 需 ≤4MHz */
    RCC_HSI_Enable(RCC_HSIOSC_DIV12);

#if defined(SLEEP_LSE_EN)
    /* LSE 路径略，本工程未启用 */
#endif

    PWR_GotoLpmMode();

#if defined(SLEEP_LSE_EN)
    /* 若启用 LSE 需在此恢复 */
#endif

    SYSCLKConfig_DeepSleep();
    LED_Init();
    SysTickDelay(200);
    PB09_SETHIGH();
}

/**
 * @brief 从 DeepSleep 唤醒后恢复系统时钟：HSE 8MHz + PLL 64MHz（与 main 中 RCC_Configuration 一致）
 */
static void SYSCLKConfig_DeepSleep(void)
{
    uint8_t res;
    RCC_HSE_Enable(RCC_HSE_MODE_OSC, 8000000, RCC_HSE_DRIVER_NORMAL, RCC_HSE_FLT_CLOSE);
    RCC_HCLKPRS_Config(RCC_HCLK_DIV1);
    RCC_PCLKPRS_Config(RCC_PCLK_DIV1);
    RCC_PLL_Enable(RCC_PLLSOURCE_HSEOSC, 8000000, RCC_PLL_MUL_8);
    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_FLASH);
    FLASH_SetLatency(FLASH_Latency_3);
    REGBITS_CLR(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_FLASH);
    res = RCC_SysClk_Switch(RCC_SYSCLKSRC_PLL);
    if (res == 0) {
        FirmwareDelay(100000);
    } else {
        PWR_Error_Handler();
    }
    RCC_HCLKPRS_Config(RCC_HCLK_DIV1);
    RCC_PCLKPRS_Config(RCC_PCLK_DIV1);
    RCC_SYSCLKSRC_Config(RCC_SYSCLKSRC_PLL);
    RCC_HSI_Disable();
}

static void BSP_PB_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOA);
    GPIO_InitStructure.Pins = GPIO_PIN_1;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    NVIC_SetPriority(GPIOA_IRQn, 0x03);
    GPIOA_INTFLAG_CLR(GPIOx_ICR_PIN1_Msk);
    NVIC_EnableIRQ(GPIOA_IRQn);
}

static void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    REGBITS_SET(CW_SYSCTRL->AHBEN, RCC_AHB_PERIPH_GPIOB);
    GPIO_InitStructure.Pins = GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    PB08_SETLOW();
    PB09_SETLOW();
}

static void PWR_Error_Handler(void)
{
    while (1) { ; }
}
