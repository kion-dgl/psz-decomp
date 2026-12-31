// FUN_overlay_14__021201cc - readable. matched: src/ov014/FUN_overlay_14__021201cc.c
/* Update main engine BG1CNT screen size, color mode, screen base, char base, and wrap bitfields. */
#define OV_SELF_021201CC
#include "psz_ov014.h"

void MainMenu_SetMainBg1Control(unsigned int screen_size, unsigned int color_mode, unsigned int screen_base, unsigned int char_base, unsigned int area_over)
{
    OvVu16 *bg1cnt = OV014_REG_BG1CNT_MAIN;
    *bg1cnt = (*bg1cnt & 0x43) | (screen_size << 14) | (color_mode << 7) | (screen_base << 8) | (char_base << 2) | (area_over << 13);
}
