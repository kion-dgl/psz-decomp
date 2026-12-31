// FUN_overlay_11__02121888 - readable. matched: src/ov011/FUN_overlay_11__02121888.c
/* Draw left and right value-spinner arrows for every visible appearance customization row. */
#define OV_SELF_02121888
#define OV011_ARM_G2D_MTX
#include "psz_ov011.h"

void CharCreate_CustomizeDrawArrows(CharCreateCustomizePanel *panel)
{
    int row_idx;
    unsigned int row_y;
    CharCreateSpriteDraw right_arrow, left_arrow;

    NNS_G2dPushMtx();
    for (row_idx = 0; row_idx < panel->visible_row_count; row_idx++) {
        vec16_zero(&right_arrow);
        G10_IconApplyDefaults(&right_arrow);
        right_arrow.glyph = 8;
        right_arrow.x = 0xd0000u;
        row_y = (OV_U32(row_idx) * 24u + 12u) << 12;
        right_arrow.y = row_y;
        right_arrow.y += 0xc0000u;
        if (row_idx == OV_S32(panel->rows.selected) && panel->arrow_anim > 0) {
            panel->arrow_anim--;
            right_arrow.x += 0x2000u;
        }
        SubHudSprite_Submit(&right_arrow, OV_U32(panel->sprite_handle));

        vec16_zero(&left_arrow);
        G10_IconApplyDefaults(&left_arrow);
        left_arrow.glyph = 7;
        left_arrow.x = 0xa0000u;
        left_arrow.y = row_y;
        left_arrow.y += 0xc0000u;
        if (row_idx == OV_S32(panel->rows.selected) && panel->arrow_anim < 0) {
            panel->arrow_anim++;
            left_arrow.x -= 0x2000u;
        }
        SubHudSprite_Submit(&left_arrow, OV_U32(panel->sprite_handle));
    }
    NNS_G2dPopMtx();
}
