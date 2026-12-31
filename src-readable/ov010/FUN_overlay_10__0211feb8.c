// FUN_overlay_10__0211feb8 - readable. matched: src/ov010/FUN_overlay_10__0211feb8.c
/* Render a vertical column of menu row buttons, highlighting the selected row index. */
#define OV_SELF_0211FEB8
#include "psz_ov010.h"

void WifiMenu_Panel_DrawRowButtons(int *panel, int selectedRow, int rowCount)
{
    int rowIdx;
    WifiMenuSpriteDesc sprite;

    for (rowIdx = 0; rowIdx < rowCount; rowIdx++) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x = 0x4000;
        sprite.y = (rowIdx * 16 + 28) << 12;
        sprite.priority = 2;
        if (rowIdx == selectedRow)
            sprite.glyph = 1;
        else
            sprite.glyph = 0;
        SubHudSprite_Submit(&sprite, panel[32]);
    }
}
