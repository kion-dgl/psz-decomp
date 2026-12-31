// FUN_overlay_18__02122a70 - readable. matched: src/ov018/FUN_overlay_18__02122a70.c
/* Submit the race header and list option sprites for the race/class selection panel. */
#define OV_SELF_02122A70
#include "psz_ov018.h"

void WirelessMenu_ClassPanelRender(int *panel, const signed char *profile_bytes)
{
    WirelessMenuSpriteDrawCompact hdr_spr, class_spr, race_spr;
    int option_count, row_idx, race_kind;
    NNS_G2dPushMtx();
    if (panel[9]) {
        vec16_zero(&hdr_spr);
        G10_IconApplyDefaults(&hdr_spr);
        hdr_spr.index = 0;
        hdr_spr.x = 81920;
        hdr_spr.y = 806912;
        SubHudSprite_Submit(&hdr_spr, OV_PTR(WirelessMenuClassPanelSprites *, panel)->sprite_handles[panel[9]]);
    }
    option_count = panel[2];
    if (panel[9]) {
        for (row_idx = 0; row_idx < option_count; row_idx++) {
            vec16_zero(&class_spr);
            G10_IconApplyDefaults(&class_spr);
            class_spr.x = 270336;
            race_kind = profile_bytes[32];
            class_spr.y = OV_U32(g_WirelessMenu_ClassRowBaseY[race_kind]
                + OV_U32(g_WirelessMenu_ClassRowStrideY[race_kind]) * row_idx + 192) << 12;
            if (row_idx == panel[1])
                class_spr.index = row_idx + 1 + option_count;
            else
                class_spr.index = row_idx + 1;
            SubHudSprite_Submit(&class_spr, OV_PTR(WirelessMenuClassPanelSprites *, panel)->sprite_handles[panel[9]]);
        }
    } else {
        for (row_idx = 0; row_idx < option_count; row_idx++) {
            vec16_zero(&race_spr);
            G10_IconApplyDefaults(&race_spr);
            race_spr.y = (OV_U32(row_idx) * 38 + 221) << 12;
            if (row_idx == panel[1]) {
                race_spr.x = 86016;
                race_spr.index = row_idx + option_count;
            } else {
                race_spr.x = 159744;
                race_spr.index = row_idx;
            }
            SubHudSprite_Submit(&race_spr, OV_PTR(WirelessMenuClassPanelSprites *, panel)->sprite_handles[panel[9]]);
        }
    }
    NNS_G2dPopMtx();
}
