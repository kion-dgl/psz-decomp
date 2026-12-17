// FUN_overlay_11__02122698 - readable. matched: src/ov011/FUN_overlay_11__02122698.c
/* Set main BG0 priority to 0 and enable the 3D BG0 layer in DISPCNT for top-screen banner rendering. */
#define OV_SELF_02122698
#include "psz_ov011.h"

void CharCreate_BannerInitDisplay(void *banner_unused)
{
    OvVu16 *bg0_cnt = OV011_REG_BG0CNT_MAIN;
    OvVu32 *disp_cnt = OV011_REG_DISPCNT_MAIN;
    unsigned int disp_layers;

    *bg0_cnt &= ~3u;
    disp_layers = (*disp_cnt & 0x1f00u) >> 8;
    *disp_cnt = (*disp_cnt & 0xffffe0ffu) | ((disp_layers | 1u) << 8);
}
