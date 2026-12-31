// FUN_overlay_11__02121cdc - readable. matched: src/ov011/FUN_overlay_11__02121cdc.c
/* Construct the race/class selection panel, restoring prior race/class selection from the draft if valid. */
#define OV_SELF_02121CDC
#define OV011_ARM_ZERO_BYTES
#include "psz_ov011.h"

void *CharCreate_RaceClassCtor(CharCreateRaceClassPanel *panel)
{
    int slot_idx;
    CharCreateDraft *draft;

    ShopRangeCursor_Ctor(panel, 3, 1);
    panel->vtable = g_CharCreate_RaceClassVtable;
    G2dBgLayer_Ctor(&panel->bg_layer_ctx);
    FbMem_ZeroBytes(panel->sprite_handles, 16);
    panel->stage_step = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        panel->sprite_handles[slot_idx] = -1;
    draft = &g_CharCreate_Draft;
    if (g_CharCreate_DraftRaceId >= 0) {
        int saved_race = OV_PTR(CharCreateVolDraft *, draft)->race_class[0];
        if (saved_race < 3 && OV_PTR(CharCreateVolDraft *, draft)->appearance[0] != 255u) {
            panel->stage_step = g_CharCreate_RaceToMenuIdx[saved_race] + 1;
            {
                int race_id = draft->race_class[0];
                unsigned int class_offset = draft->appearance[0] - g_CharCreate_RaceClassBase[race_id];
                panel->option_count = OV_S32(g_CharCreate_RaceClassCount[race_id]);
                panel->cursor_idx = OV_S32(class_offset);
            }
        }
    }
    CharCreate_RaceClassInitGraphics(panel);
    return panel;
}
