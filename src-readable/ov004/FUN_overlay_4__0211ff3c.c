// FUN_overlay_4__0211ff3c - readable. matched: src/ov004/FUN_overlay_4__0211ff3c.c
/* Resolve consumable stack count and draw the action palette count digit badge. */
#define OV_SELF_0211FF3C
#include "psz_ov004.h"

void FieldHud_PaletteDrawItemCount(void *palette, int slot_pos, int action_id)
{
    FieldHudPos3 points;
    FieldHudU16x11 frames;
    FieldHudDraw sprite;

    if (FieldHud_PaletteIsResReady(palette) == 1) {
        int count;
        points = g_FieldHud_PaletteCountPos;
        frames = g_FieldHud_PaletteCountGlyphs;
        count = FieldHud_PaletteCountBagItem(palette, action_id);
        if (count > 10)
            count = 10;
        if (count >= 0) {
            vec16_zero(&sprite);
            sprite.h[0] = frames.h[count];
            G8Minimap_CopyBasePos(sprite.xy, points.xy[slot_pos]);
            SubHudSprite_Submit(&sprite, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
        }
    }
}
