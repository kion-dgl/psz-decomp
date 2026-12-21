// FUN_overlay_11__02121940 - readable. matched: src/ov011/FUN_overlay_11__02121940.c
/* Draw customization row highlights, voice-preview Y hint, and CAST-specific part label overlays. */
#define OV_SELF_02121940
#include "psz_ov011.h"

void CharCreate_CustomizeDrawLabels(CharCreateCustomizePanel *panel, CharCreateDraft *draft)
{
    int glyph_id;
    int row_idx;
    CharCreateSpriteDraw hint_spr;

    NNS_G2dPushMtx();
    glyph_id = OV_S32(panel->rows.selected);
    if (glyph_id == 4 && CharCreate_RowListGetRow(&panel->rows, 4)->value <= 7u) {
        vec16_zero(&hint_spr);
        G10_IconApplyDefaults(&hint_spr);
        hint_spr.glyph = 17;
        hint_spr.x = 0x10000u;
        hint_spr.y = 0x126000u;
        SubHudSprite_Submit(&hint_spr, OV_U32(panel->sprite_handle));
    }
    if (glyph_id <= 3 && draft->race_class[0] == 2)
        glyph_id = OV_U32(glyph_id) * 2u + 10u;
    CharCreate_CustomizeDrawRowIcon(panel, OV_S32(panel->rows.selected), OV_U32(glyph_id));
    if (draft->race_class[0] == 2) {
        for (row_idx = 0; row_idx <= 3; row_idx++)
            CharCreate_CustomizeDrawRowIcon(panel, row_idx, OV_U32(2 * row_idx + 9));
    }
    NNS_G2dPopMtx();
}
