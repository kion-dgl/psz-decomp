// FUN_overlay_18__0211eb04 - readable. matched: src/ov018/FUN_overlay_18__0211eb04.c
/* Draw left and right selector arrows for each visible customization row with nudge animation. */
#define OV_SELF_0211EB04
#define OV018_ARM_G2D_MTX
#include "psz_ov018.h"

void WirelessMenu_CustomizeDrawArrows(int *panel)
{
    WirelessMenuSpriteDraw right_arrow, left_arrow;
    int row_idx;
    NNS_G2dPushMtx();
    for (row_idx = 0; row_idx < panel[23]; row_idx++) {
        int base_y;
        vec16_zero(&right_arrow);
        G10_IconApplyDefaults(&right_arrow);
        right_arrow.glyph = 8;
        right_arrow.x = 851968;
        base_y = (24 * row_idx + 12) << 12;
        right_arrow.y = base_y;
        right_arrow.y = base_y + 786432;
        if (row_idx == panel[18] && panel[21] > 0) {
            panel[21]--;
            right_arrow.x += 8192;
        }
        SubHudSprite_Submit(&right_arrow, panel[17]);
        vec16_zero(&left_arrow);
        G10_IconApplyDefaults(&left_arrow);
        left_arrow.glyph = 7;
        left_arrow.x = 655360;
        left_arrow.y = base_y;
        left_arrow.y = base_y + 786432;
        if (row_idx == panel[18] && panel[21] < 0) {
            panel[21]++;
            left_arrow.x -= 8192;
        }
        SubHudSprite_Submit(&left_arrow, panel[17]);
    }
    NNS_G2dPopMtx();
}
