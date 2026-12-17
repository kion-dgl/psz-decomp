// FUN_overlay_12__0212d710 - readable. matched: src/ov012/FUN_overlay_12__0212d710.c
/* Submit the Wi-Fi link-strength icon sprite during multiplayer sessions. */
#define OV_SELF_0212D710
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawWifiIcon(void) {
    Draw sprite;
    unsigned int glyph;
    if (G8NetMode_IsMultiplayer(OV_VPTR(g_Arm9_NetSessionCtx))) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x = 0x1000;
        sprite.y = 0xaf000;
        if (!g_CityFacB_CatalogUiState[4]) sprite.y += 0xc0000;
        glyph = OV_U16(WM_GetAID());
        if (GameConfig_IsWifiEnabled(OV_VPTR(g_Arm9_NetSessionCtx))) sprite.a = OV_U16(glyph);
        else sprite.a = OV_U16((glyph + 4));
        SubHudSprite_Submit(&sprite, g_CityFacB_CatalogUiState[3]);
    }
}
