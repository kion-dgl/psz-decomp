// FUN_overlay_11__02121c3c - readable. matched: src/ov011/FUN_overlay_11__02121c3c.c
/* Confirm race selection to advance to class list, or confirm class selection to preload voices and customize. */
#define OV_SELF_02121C3C
#include "psz_ov011.h"

int CharCreate_RaceClassOnConfirm(CharCreateRaceClassPanel *panel, short *out_event)
{
    if (!panel->stage_step) {
        panel->stage_step = panel->cursor_idx + 1;
        panel->option_count = OV_S32(g_CharCreate_RaceClassCount[OV_PTR(int *, g_CharCreate_RaceClassConfig[1])[panel->cursor_idx]]);
        panel->cursor_idx = 0;
    } else {
        out_event[0] = 5;
        out_event[1] = 1;
        CharCreate_DraftPreloadVoices(&g_CharCreate_Draft);
    }
    return 1;
}
