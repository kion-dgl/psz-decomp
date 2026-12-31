// FUN_overlay_11__02121c80 - readable. matched: src/ov011/FUN_overlay_11__02121c80.c
/* Cancel class selection back to race selection, or cancel race selection to exit character creation. */
#define OV_SELF_02121C80
#define OV011_RACEID_ARRAY
#include "psz_ov011.h"

int CharCreate_RaceClassOnCancel(CharCreateRaceClassPanel *panel, short *out_event)
{
    void *banner;

    if (panel->stage_step) {
        int race_cursor;
        panel->stage_step = 0;
        race_cursor = g_CharCreate_RaceToMenuIdx[OV_S8_AT(g_CharCreate_DraftRaceId, 0)];
        panel->option_count = 3;
        panel->cursor_idx = race_cursor;
        return 1;
    }
    out_event[0] = 12;
    out_event[1] = 3;
    banner = CharCreate_BannerGetInstanceAlt();
    if (banner)
        CharCreate_BannerStop(banner);
    return 1;
}
