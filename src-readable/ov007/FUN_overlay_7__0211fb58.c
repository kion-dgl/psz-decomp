// FUN_overlay_7__0211fb58 - readable. matched: src/ov007/FUN_overlay_7__0211fb58.c
/* Configure the main-engine BG1 control register bitfields while preserving mask bits 0x43. */
#define OV_SELF_0211FB58
#include "psz_ov007.h"

void ResultScreen_SetMainBg1Control(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base, unsigned int ext_pltt)
{
    OvVu16 *bg1_cnt = OV007_REG_MAIN_BG1CNT_PTR;

    *bg1_cnt = (*bg1_cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2) | (ext_pltt << 13);
}
