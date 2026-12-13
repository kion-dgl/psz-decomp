// FUN_overlay_11__02121e8c - readable. matched: src/ov011/FUN_overlay_11__02121e8c.c
/* Render the race selection buttons or the per-race class list sprites on the sub screen. */
#define OV_SELF_02121E8C
#include "psz_ov011.h"

void CharCreate_RaceClassRender(CharCreateRaceClassPanel *panel, CharCreateDraft *draft)
{
    CharCreateSpriteDraw backdrop_spr, class_spr, race_spr;
    int count, item_idx;

    NNS_G2dPushMtx();
    if (panel->stage_step) {
        vec16_zero(&backdrop_spr);
        G10_IconApplyDefaults(&backdrop_spr);
        backdrop_spr.glyph = 0;
        backdrop_spr.x = 0x14000u;
        backdrop_spr.y = 0xc5000u;
        SubHudSprite_Submit(&backdrop_spr, OV_U32(panel->sprite_handles[panel->stage_step]));
    }
    count = panel->option_count;
    if (panel->stage_step) {
        for (item_idx = 0; item_idx < count; item_idx++) {
            int race_id;
            vec16_zero(&class_spr);
            G10_IconApplyDefaults(&class_spr);
            class_spr.x = 0x42000u;
            race_id = draft->race_class[0];
            class_spr.y = (g_CharCreate_ClassItemBaseY[race_id] + g_CharCreate_ClassItemStepY[race_id] * OV_U32(item_idx) + 192u) << 12;
            if (item_idx == panel->cursor_idx)
                class_spr.glyph = OV_U16(OV_U32(item_idx) + 1u + OV_U32(count));
            else
                class_spr.glyph = OV_U16(OV_U32(item_idx) + 1u);
            SubHudSprite_Submit(&class_spr, OV_U32(panel->sprite_handles[panel->stage_step]));
        }
    } else {
        for (item_idx = 0; item_idx < count; item_idx++) {
            vec16_zero(&race_spr);
            G10_IconApplyDefaults(&race_spr);
            race_spr.y = (OV_U32(item_idx) * 38u + 221u) << 12;
            if (item_idx == panel->cursor_idx) {
                race_spr.x = 0x15000u;
                race_spr.glyph = OV_U16(OV_U32(item_idx) + OV_U32(count));
            } else {
                race_spr.x = 0x27000u;
                race_spr.glyph = OV_U16(item_idx);
            }
            SubHudSprite_Submit(&race_spr, OV_U32(panel->sprite_handles[panel->stage_step]));
        }
    }
    NNS_G2dPopMtx();
}
