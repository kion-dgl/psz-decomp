// FUN_overlay_10__02121b24 - readable. matched: src/ov010/FUN_overlay_10__02121b24.c
/* Render the sub-screen profile info-card frame and status icons when local-profile mode is active. */
#define OV_SELF_02121B24
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void WifiMenu_InfoCard_Render(int *card)
{
    WifiMenuSpriteDesc sprite;

    if (card[33] & 1) {
        NNS_G2dPushMtx();
        sprite.glyph = 0;
        sprite.attr = 0;
        sprite.priority = 0;
        G10_IconApplyDefaults(&sprite);
        G8Minimap_CopyBasePos(&sprite.x, g_WifiMenu_InfoCardIconPos0);
        sprite.glyph = 0;
        SubHudSprite_Submit(&sprite, card[2]);
        G10_IconApplyDefaults(&sprite);
        G8Minimap_CopyBasePos(&sprite.x, g_WifiMenu_InfoCardIconPos1);
        sprite.glyph = 1;
        SubHudSprite_Submit(&sprite, card[2]);
        if (!(card[33] & 2)) {
            G10_IconApplyDefaults(&sprite);
            G8Minimap_CopyBasePos(&sprite.x, g_WifiMenu_InfoCardIconPos2);
            sprite.glyph = 2;
            SubHudSprite_Submit(&sprite, card[2]);
        }
        NNS_G2dPopMtx();
    }
}
