// FUN_overlay_13__0211ea54 - readable. matched: src/ov013/FUN_overlay_13__0211ea54.c
/* Submit the host/join option sprites for the mode selection menu and save the highlighted index. */
#define OV_SELF_0211ea54
#define OV013_ARM_INTERWORK_DECLS
#include "psz_ov013.h"

int MpModeSelectMenu_Update(MpModeSelectMenu *menu)
{
    MpSpriteItem sprite_item;
    int selected = menu->selected;
    int row_index, pos_y;
    MpSubHudMgr *renderer = SubHudMgr_GetOrCreate();

    NNS_G2dPushMtx();
    for (row_index = 0; row_index < 2; row_index++) {
        pos_y = ((row_index + 1) * 22 + 246) << 12;
        sprite_item.glyph = 0;
        sprite_item.palette = 0;
        sprite_item.priority = 0;
        G10_IconApplyDefaults(&sprite_item);
        sprite_item.glyph = 15;
        sprite_item.x = 262144;
        sprite_item.y = pos_y + 8192;
        SubHudSlot_SubmitSprite(renderer, &sprite_item, 3);
        G10_IconApplyDefaults(&sprite_item);
        sprite_item.x = 524288;
        sprite_item.y = pos_y;
        sprite_item.glyph = g_MpLobby_ModeGlyphTable[row_index];
        if (row_index == menu->selected)
            sprite_item.glyph++;
        SubHudSlot_SubmitSprite(renderer, &sprite_item, 3);
    }
    NNS_G2dPopMtx();
    FieldHudPrompt_RenderOverlays(renderer);
    MpLobby_SetSelectedMode(selected);
    return 1;
}
