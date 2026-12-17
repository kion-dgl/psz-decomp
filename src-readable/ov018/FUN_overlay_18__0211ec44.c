// FUN_overlay_18__0211ec44 - readable. matched: src/ov018/FUN_overlay_18__0211ec44.c
/* Submit a single customization row label sprite at its row coordinate. */
#define OV_SELF_0211EC44
#include "psz_ov018.h"

void WirelessMenu_CustomizeDrawRowIcon(int *panel, int row_idx, int icon_kind)
{
    WirelessMenuSpriteDraw icon_draw;
    vec16_zero(&icon_draw);
    G10_IconApplyDefaults(&icon_draw);
    icon_draw.glyph = icon_kind;
    if (row_idx != 6)
        icon_draw.x = 0x10000;
    else
        icon_draw.x = 0x33000;
    icon_draw.y = (row_idx * 24 + 198) << 12;
    if (g_WirelessMenu_OptionsFlags.flags[1] == 1 && icon_kind == 6)
        icon_draw.y = 0x149000;
    SubHudSprite_Submit(&icon_draw, panel[17]);
}
