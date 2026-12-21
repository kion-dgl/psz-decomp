// FUN_overlay_18__02122864 - readable. matched: src/ov018/FUN_overlay_18__02122864.c
/* Step back from class select to race select, or cancel out and idle the 2D backdrop. */
#define OV_SELF_02122864
#include "psz_ov018.h"

int WirelessMenu_ClassPanelOnCancel(int *panel, short *out_event)
{
    void *backdrop;
    if (panel[9]) {
        int race_slot;
        panel[9] = 0;
        race_slot = g_WirelessMenu_RaceToSlotIndex[*OV_PTR(signed char *, g_WirelessMenu_DraftRace)];
        panel[2] = 3;
        panel[1] = race_slot;
        return 1;
    }
    out_event[0] = 12;
    out_event[1] = 3;
    backdrop = WirelessMenu_BackdropGetInstanceB();
    if (backdrop)
        WirelessMenu_BackdropSetIdle(backdrop);
    return 1;
}
