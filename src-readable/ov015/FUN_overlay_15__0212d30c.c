// FUN_overlay_15__0212d30c - readable. matched: src/ov015/FUN_overlay_15__0212d30c.c
/* Handle D-pad scrolling, touch selection, and row animation. */
#define OV_SELF_0212D30C
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_6
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSONSCROLLEVENT_1
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSSCROLLSTEP_1
#define OV015A_V_WIFIPLAYB_TASKCREATE_6
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsTick(void)
{
    unsigned char *owner = g_WifiPlayA_ManualSettingsState.owner;
    void *task;
    int remainder;
    if (OV_VPTR_AT(owner, 56)) return;
    if (owner[0x41]) owner[0x41]--;
    switch (WifiPlayB_ScrollbarIsDragging()) {
    case 1:
        g_WifiPlayA_ManualSettingsState.owner[0x45] = 1;
        break;
    case 2:
        if (g_WifiPlayA_ManualSettingsState.owner[0x41] == 0) {
            WifiPlayA_CursorClear();
            g_WifiPlayA_ManualSettingsState.scroll = (unsigned short)((WifiPlayB_ScrollbarGetPos() * 145) / 55);
            WifiPlayA_ManualSettingsRefreshRows();
            g_WifiPlayA_ManualSettingsState.owner[0x41] = 4;
        }
        break;
    case 3:
        g_WifiPlayA_ManualSettingsState.owner[0x45] = 0;
        g_WifiPlayA_ManualSettingsState.scroll = (unsigned short)((WifiPlayB_ScrollbarGetPos() * 145) / 55);
        WifiPlayB_SoundPlaySe(19);
        WifiPlayA_ManualSettingsRefreshRows();
        remainder = FX_ModS32(g_WifiPlayA_ManualSettingsState.scroll, 29);
        if (remainder == 0)
            WifiPlayA_ManualSettingsRefreshHighlight(); else if (remainder < 16) {
            task = WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsScrollStep, 0, 120);
            OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) = task;
        } else {
            task = WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsOnScrollEvent, 0, 120);
            OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) = task;
        }
        break;
    case 4:
        if (g_WifiPlayA_ManualSettingsState.scroll == 0) {
            if (!g_WifiPlayA_ManualSettingsState.owner[0x46]) {
                WifiPlayB_SoundPlaySe(9);
                g_WifiPlayA_ManualSettingsState.owner[0x46] = 1;
            }
        } else {
            WifiPlayB_SoundPlaySe(19);
            task = WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsScrollStep, 0, 120);
            OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) = task;
        }
        break;
    case 6:
        if (g_WifiPlayA_ManualSettingsState.scroll == 145) {
            if (!g_WifiPlayA_ManualSettingsState.owner[0x46]) {
                WifiPlayB_SoundPlaySe(9);
                g_WifiPlayA_ManualSettingsState.owner[0x46] = 1;
            }
        } else {
            WifiPlayB_SoundPlaySe(19);
            task = WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsOnScrollEvent, 0, 120);
            OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) = task;
        }
        break;
    case 5:
    case 7:
        g_WifiPlayA_ManualSettingsState.owner[0x46] = 0;
        break;
    }
}
