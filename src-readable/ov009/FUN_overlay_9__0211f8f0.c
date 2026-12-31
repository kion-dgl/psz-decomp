// FUN_overlay_9__0211f8f0 - readable. matched: src/ov009/FUN_overlay_9__0211f8f0.c
/* Submit the three mode-select option sprites, highlight the active row, and persist cursor index. */
#include "psz_ov009.h"

int OptionMenu_ModeSelectDraw(int *menu)
{
    void *sub_hud = SubHudMgr_GetOrCreate();
    int item_idx;
    OptionMenuSpriteDraw sprite;

    NNS_G2dPushMtx();
    for (item_idx = 0; item_idx < 3; item_idx++) {
        sprite.glyph_id = 0;
        sprite.attr_a = 0;
        sprite.attr_b = 0;
        sprite.glyph_id = 0;
        sprite.attr_a = 0;
        sprite.attr_b = 0;
        sprite.pos_y = 0;
        sprite.pos_x = 0;
        sprite.pos_x = 0x80000;
        sprite.pos_y = (27 * (item_idx + 1) + 228) * 4096;
        sprite.glyph_id = g_OptionMenu_ModeSelectGlyphs[item_idx];
        if (item_idx == menu[1])
            sprite.glyph_id++;
        SubHudSlot_SubmitSprite(sub_hud, &sprite, 3);
    }
    NNS_G2dPopMtx();
    FieldHudPrompt_RenderOverlays(sub_hud);
    OptionMenu_SetCursorIndex(menu[1]);
    return 1;
}
