// FUN_overlay_18__021225ac - readable. matched: src/ov018/FUN_overlay_18__021225ac.c
/* Enable main BG0 at priority 0 for the 3D/2D backdrop preview layer. */
#define OV_SELF_021225AC
#include "psz_ov018.h"

void WirelessMenu_BackdropSetupDisplay(void *unused_backdrop)
{
    OvVu16 *bg0_cnt = OV018_REG_BG0CNT_MAIN_PTR;
    OvVu32 *disp_cnt = OV018_REG_DISPCNT_MAIN_PTR;
    unsigned int plane_bits;
    *bg0_cnt &= ~3u;
    plane_bits = (*disp_cnt & 0x1f00) >> 8;
    *disp_cnt = (*disp_cnt & 0xffffe0ff) | ((plane_bits | 1) << 8);
}
