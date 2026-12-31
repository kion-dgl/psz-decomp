// FUN_overlay_10__0211ff08 - readable. matched: src/ov010/FUN_overlay_10__0211ff08.c
/* Render the confirmation prompt box sprite and optional cursor highlight on the selected row. */
#define OV_SELF_0211FF08
#include "psz_ov010.h"

void WifiMenu_Panel_DrawPromptBox(int *panel, int selectedRow)
{
    WifiMenuSpriteDesc sprite;

    vec16_zero(&sprite);
    if (selectedRow >= 0) {
        G10_IconApplyDefaults(&sprite);
        sprite.x = 0x15000;
        sprite.y = (selectedRow * 10 + 104) << 12;
        sprite.glyph = 1;
        SubHudSprite_Submit(&sprite, panel[33]);
    }
    G10_IconApplyDefaults(&sprite);
    sprite.x = 0x14000;
    sprite.y = 0x30000;
    sprite.glyph = 0;
    SubHudSprite_Submit(&sprite, panel[33]);
}
