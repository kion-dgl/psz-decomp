// FUN_overlay_9__02120224 - readable. matched: src/ov009/FUN_overlay_9__02120224.c
/* Update sub-engine BG3CNT size, color mode, screen-base, and char-base bitfields while preserving 0x43. */
#define OV_SELF_02120224
#include "psz_ov009.h"

void OptionMenu_SetSubBg3Control(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base)
{
    OvVu16 *bg3cnt = OV_REG_SUB_BG3CNT;

    *bg3cnt = (*bg3cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2);
}
