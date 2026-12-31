// FUN_overlay_18__0211ebbc - readable. matched: src/ov018/FUN_overlay_18__0211ebbc.c
/* Submit the active row highlight, voice test prompt, and CAST-specific label overlays. */
#define OV_SELF_0211EBBC
#include "psz_ov018.h"

void WirelessMenu_CustomizeDrawLabels(int *panel, signed char *profile_bytes)
{
    int icon_kind;
    WirelessMenuSpriteDraw prompt_draw;
    NNS_G2dPushMtx();
    icon_kind = panel[18];
    if (icon_kind == 4 && WirelessMenu_OptionListGet(panel + 18, 4)[0] <= 7) {
        vec16_zero(&prompt_draw);
        G10_IconApplyDefaults(&prompt_draw);
        prompt_draw.glyph = 17;
        prompt_draw.x = 0x10000;
        prompt_draw.y = 0x126000;
        SubHudSprite_Submit(&prompt_draw, panel[17]);
    }
    if (icon_kind <= 3 && profile_bytes[32] == 2)
        icon_kind = icon_kind * 2 + 10;
    WirelessMenu_CustomizeDrawRowIcon(panel, panel[18], icon_kind);
    if (profile_bytes[32] == 2) {
        int row_idx;
        for (row_idx = 0; row_idx <= 3; row_idx++)
            WirelessMenu_CustomizeDrawRowIcon(panel, row_idx, row_idx * 2 + 9);
    }
    NNS_G2dPopMtx();
}
