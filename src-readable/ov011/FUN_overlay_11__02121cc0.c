// FUN_overlay_11__02121cc0 - readable. matched: src/ov011/FUN_overlay_11__02121cc0.c
/* Per-frame update for the race/class panel: sync draft race/class and draw menu options. */
#define OV_SELF_02121CC0
#include "psz_ov011.h"

int CharCreate_RaceClassUpdate(CharCreateRaceClassPanel *panel)
{
    CharCreate_RaceClassApplyToDraft(panel, &g_CharCreate_Draft);
    CharCreate_RaceClassRender(panel, &g_CharCreate_Draft);
    return 0;
}
