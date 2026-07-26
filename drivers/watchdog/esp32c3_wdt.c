#include <drivers/watchdog.h>
#include <stdint.h>

static void disable_timg_watchdog(uint32_t config_reg, uint32_t feed_reg,
                                  uint32_t protect_reg) {
    volatile uint32_t *config = (volatile uint32_t *)config_reg;

    *(volatile uint32_t *)protect_reg = WDT_WKEY_VALUE;

    *config &= ~(TIMG_WDT_EN | TIMG_WDT_FLASHBOOT_MOD_EN | TIMG_WDT_STG0_MASK |
                 TIMG_WDT_STG1_MASK | TIMG_WDT_STG2_MASK | TIMG_WDT_STG3_MASK);
    *config |= TIMG_WDT_CONF_UPDATE_EN;
    *(volatile uint32_t *)feed_reg = WDT_FEED_VALUE;

    *(volatile uint32_t *)protect_reg = 0;
}

void disable_watchdog(void) {
    volatile uint32_t *reg;

    disable_timg_watchdog(TIMG0_WDTCONFIG0_REG, TIMG0_WDTFEED_REG,
                          TIMG0_WDTWPROTECT_REG);
    disable_timg_watchdog(TIMG1_WDTCONFIG0_REG, TIMG1_WDTFEED_REG,
                          TIMG1_WDTWPROTECT_REG);

    *(volatile uint32_t *)RTC_CNTL_WDTWPROTECT_REG = RTC_CNTL_WDT_WKEY_VALUE;

    reg = (volatile uint32_t *)RTC_CNTL_WDTCONFIG0_REG;
    *reg &= ~(RTC_CNTL_WDT_EN | RTC_CNTL_WDT_FLASHBOOT_MOD_EN |
              RTC_CNTL_WDT_STG0_MASK | RTC_CNTL_WDT_STG1_MASK |
              RTC_CNTL_WDT_STG2_MASK | RTC_CNTL_WDT_STG3_MASK);
    *(volatile uint32_t *)RTC_CNTL_WDTFEED_REG = WDT_FEED_VALUE;

    *(volatile uint32_t *)RTC_CNTL_WDTWPROTECT_REG = 0;

    *(volatile uint32_t *)RTC_CNTL_SWD_WPROTECT_REG = RTC_CNTL_SWD_WKEY_VALUE;
    *(volatile uint32_t *)RTC_CNTL_SWD_CONF_REG =
        RTC_CNTL_SWD_DISABLE | RTC_CNTL_SWD_AUTO_FEED_EN | RTC_CNTL_SWD_FEED |
        RTC_CNTL_SWD_RST_FLAG_CLR;
    *(volatile uint32_t *)RTC_CNTL_SWD_WPROTECT_REG = 0;
}
