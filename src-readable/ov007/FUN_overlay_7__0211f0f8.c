// FUN_overlay_7__0211f0f8 - readable. matched: src/ov007/FUN_overlay_7__0211f0f8.c
/* Configure the sub-engine BG3 control register bitfields while preserving mask bits 0x43. */
#define OV_SELF_0211F0F8
#include "psz_ov007.h"

void ResultScreen_SetSubBg3Control(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base)
{
    OvVu16 *bg3_cnt = OV007_REG_SUB_BG3CNT_PTR;

    *bg3_cnt = (*bg3_cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2);
}
