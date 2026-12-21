// FUN_overlay_14__02121090 - readable. matched: src/ov014/FUN_overlay_14__02121090.c
/* Dispatch the chosen main menu mode option and emit the corresponding transition event. */
#define OV_SELF_02121090
#include "psz_ov014.h"

int MainMenu_ModeSelectOnConfirm(MainMenuModeSelect *panel, MainMenuEvent *out_event)
{
    switch (panel->selected_idx) {
    case 0:
        GameConfig_SetSubMode(g_MainMenu_GameConfigShort, 0);
        GameConfig_SetMode(g_MainMenu_GameConfigShort, 0);
        GameConfig_SetLinkState(g_MainMenu_GameConfigShort, -1);
        out_event->type = 11;
        out_event->id = 1;
        break;
    case 1:
        out_event->type = 11;
        out_event->id = 4;
        break;
    case 2:
        out_event->type = 11;
        out_event->id = 5;
        break;
    case 3:
        g_MainMenu_OptionsFlags[1] = 1;
        out_event->type = 11;
        out_event->id = 9;
        break;
    case 4:
        out_event->type = 4;
        out_event->id = 1;
        break;
    }
    return 1;
}
