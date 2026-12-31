// FUN_overlay_11__02121d70 - readable. matched: src/ov011/FUN_overlay_11__02121d70.c
/* Destruct the race/class selection panel, releasing all 4 sprite banks and clearing sub BG0 VRAM. */
#define OV_SELF_02121D70
#include "psz_ov011.h"

void *CharCreate_RaceClassDtor(CharCreateRaceClassPanel *panel)
{
    int slot_idx;
    unsigned int vram_size;

    panel->vtable = g_CharCreate_RaceClassVtable;
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (panel->sprite_handles[slot_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &panel->sprite_handles[slot_idx]);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    vram_size = OV011_BG_CHAR_SIZE_U(panel->bg_layer_ctx);
    AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(), vram_size);
    vram_size = OV011_BG_SCR_SIZE_U(panel->bg_layer_ctx);
    AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(), vram_size);
    UiV6_TouchMenuBaseDtor(&panel->bg_layer_ctx);
    return panel;
}
