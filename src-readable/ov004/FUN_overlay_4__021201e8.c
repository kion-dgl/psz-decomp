// FUN_overlay_4__021201e8 - readable. matched: src/ov004/FUN_overlay_4__021201e8.c
/* Update main/sub LCD display control bitfields while preserving mask 0x43. */
#define OV_SELF_021201E8
#include "psz_ov004.h"

void FieldHud_CoreWriteDispRegs(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base)
{
    OvVu16 *bg3_cnt = OV004_REG_BG3CNT_SUB;

    *bg3_cnt = (*bg3_cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2);
}
