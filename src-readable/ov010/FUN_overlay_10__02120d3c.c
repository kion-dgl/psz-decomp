// FUN_overlay_10__02120d3c - readable. matched: src/ov010/FUN_overlay_10__02120d3c.c
/* Confirm a keyboard key while editing, or close the nickname confirmation dialog when finished. */
#define OV_SELF_02120D3C
#include "psz_ov010.h"

int WifiMenu_NameEntry_Confirm(WifiMenuNameEntry *screen, WifiMenuEvent *outEvent)
{
    if (!screen->state) {
        screen->inputHandled = 1;
        if (WifiMenu_Kb_ConfirmKey(WifiMenu_Kb_GetOrCreate()))
            return 1;
        StageAudio_PlayCue(0, 5, 0, 0, -1);
        return 0;
    }
    outEvent->type = 5;
    if (screen->mode == 1) {
        outEvent->kind = 2;
        outEvent->payload = screen->friendIndex;
        WifiMenu_RequestReturnFriendList();
    } else {
        outEvent->kind = 0;
        WifiMenu_RequestReturnMain();
    }
    return 1;
}
