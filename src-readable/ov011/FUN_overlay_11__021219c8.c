// FUN_overlay_11__021219c8 - readable. matched: src/ov011/FUN_overlay_11__021219c8.c
/* Submit a single customization row highlight or label sprite at the row's screen coordinates. */
#define OV_SELF_021219C8
#include "psz_ov011.h"

void CharCreate_CustomizeDrawRowIcon(CharCreateCustomizePanel *panel, int row_idx, int glyph_kind)
{
    CharCreateSpriteDraw row_spr;

    vec16_zero(&row_spr);
    G10_IconApplyDefaults(&row_spr);
    row_spr.glyph = OV_U16(glyph_kind);
    if (row_idx != 6)
        row_spr.x = 0x10000u;
    else
        row_spr.x = 0x33000u;
    row_spr.y = OV_U32(row_idx * 24 + 198) << 12;
    if (g_CharCreate_ModeFlags[1] == 1 && glyph_kind == 6)
        row_spr.y = 0x149000u;
    SubHudSprite_Submit(&row_spr, OV_U32(panel->sprite_handle));
}
