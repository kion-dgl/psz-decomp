// FUN_overlay_10__0212008c - readable. matched: src/ov010/FUN_overlay_10__0212008c.c
/* Update main BG1CNT screen-size, color, base, and wrap bitfields while preserving mask 0x43. */
#define OV_SELF_0212008C
#include "psz_ov010.h"

void WifiMenu_Panel_SetMainBg1Control(unsigned int screenSize, unsigned int colorMode,
                                      unsigned int screenBase, unsigned int charBase,
                                      unsigned int areaOver)
{
    OvVu16 *bg1Cnt = OV10_REG_MAIN_BG1CNT;

    *bg1Cnt = (*bg1Cnt & 0x43) | (screenSize << 14) | (colorMode << 7) |
              (screenBase << 8) | (charBase << 2) | (areaOver << 13);
}
