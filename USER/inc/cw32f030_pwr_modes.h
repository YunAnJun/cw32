/*
 * cw32f030_pwr_modes.h
 * 低功耗模式选择（参照 PWR_CurrentConsumption 例程）
 */

#ifndef _CW32F030_PWR_MODES_H
#define _CW32F030_PWR_MODES_H

#if !defined (SLEEP_MODE) && !defined (DEEPSLEEP_MODE)
    /* 取消注释其一以选择低功耗模式 */
    //#define SLEEP_MODE
    #define DEEPSLEEP_MODE
#endif

//#define SLEEP_LSE_EN

#if !defined (SLEEP_MODE) && !defined (DEEPSLEEP_MODE)
    #error "请在 cw32f030_pwr_modes.h 中选择 SLEEP_MODE 或 DEEPSLEEP_MODE"
#endif

void SleepModeTest(void);
void DeepSleepModeTest(void);

#endif /* _CW32F030_PWR_MODES_H */
