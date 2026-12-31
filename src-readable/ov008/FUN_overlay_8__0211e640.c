// FUN_overlay_8__0211e640 - readable. matched: src/ov008/FUN_overlay_8__0211e640.c
/* Update the main engine BG3CNT size, palette, screen-base, and char-base bitfields. */
#include "psz_ov_boot.h"

void Ov008_SetBg3Control(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base)
{
    OvVu16 *bg3cnt = OV_REG_BG3CNT_MAIN;
    *bg3cnt = (*bg3cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2);
}
