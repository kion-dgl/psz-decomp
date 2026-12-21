// FUN_overlay_10__02121d94 - readable. matched: src/ov010/FUN_overlay_10__02121d94.c
/* Update sub-engine BG3CNT screen-size, color, and base bitfields while preserving mask 0x43. */
#define OV_SELF_02121D94
#include "psz_ov010.h"

void WifiMenu_InfoCard_SetSubBg3Control(unsigned int screenSize, unsigned int colorMode,
                                        unsigned int screenBase, unsigned int charBase)
{
    OvVu16 *subBg3 = OV10_REG_SUB_BG3CNT;

    *subBg3 = (*subBg3 & 0x43) | (screenSize << 14) | (colorMode << 7) |
              (screenBase << 8) | (charBase << 2);
}
