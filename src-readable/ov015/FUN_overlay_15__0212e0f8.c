// FUN_overlay_15__0212e0f8 - readable. matched: src/ov015/FUN_overlay_15__0212e0f8.c
/* Move manual settings focus up, down, left, or right. */
#define OV_SELF_0212E0F8
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_19
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSONSCROLLEVENT_2
#define OV015A_V_WIFIPLAYA_MANUALSETTINGSSCROLLSTEP_2
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsMoveCursor(int dir)
{
    unsigned char *cfg = WifiPlayB_ConfigGetActiveSlot();
    int mode = 0;
    unsigned char st = g_WifiPlayA_ManualSettingsState.st;

    if (st == 8 && cfg[0xf5] == 0 && (dir == 0 || dir == 2)) {
        return;
    }

    switch (st) {
    case 0:
        if (dir == 1)
            g_WifiPlayA_ManualSettingsState.st = 11; else if (dir == 3)
                g_WifiPlayA_ManualSettingsState.sub++; else
                    mode = 2;
        break;
    case 10:
        if (dir == 1)
            g_WifiPlayA_ManualSettingsState.sub--; else if (dir == 3)
                g_WifiPlayA_ManualSettingsState.st = g_WifiPlayA_ManualSettingsState.owner[0x42]; else
                    mode = 2;
        break;
    case 11:
        if (dir == 1) {
            if (g_WifiPlayA_ManualSettingsState.owner[0x47]) {
                return;
            }
            WifiPlayB_SoundPlaySe(9);
            g_WifiPlayA_ManualSettingsState.owner[0x47] = 1;
            return;
        } else if (dir == 3) {
            g_WifiPlayA_ManualSettingsState.st = 0;
            g_WifiPlayA_ManualSettingsState.sub = 0;
            g_WifiPlayA_ManualSettingsState.val = 0;
            WifiPlayA_ManualSettingsRefreshRows();
            WifiPlayB_ScrollbarSetCallback(0);
        } else
            mode = 2;
        break;
    case 12:
    case 13:
        g_WifiPlayA_ManualSettingsState.owner[0x42] = st;
        if (dir == 1) {
            g_WifiPlayA_ManualSettingsState.st = 10;
            g_WifiPlayA_ManualSettingsState.sub = 3;
            g_WifiPlayA_ManualSettingsState.val = 0x91;
            WifiPlayA_ManualSettingsRefreshRows();
            WifiPlayB_ScrollbarSetCallback(0x37);
        } else if (dir == 3) {
            if (g_WifiPlayA_ManualSettingsState.owner[0x47]) {
                return;
            }
            WifiPlayB_SoundPlaySe(9);
            g_WifiPlayA_ManualSettingsState.owner[0x47] = 1;
            return;
        } else if (st == 12)
            g_WifiPlayA_ManualSettingsState.st = 13;
        else
            g_WifiPlayA_ManualSettingsState.st = 12;
        break;
    default:
        if (dir == 1) {
            if (g_WifiPlayA_ManualSettingsState.sub)
                g_WifiPlayA_ManualSettingsState.sub--; else {
                WifiPlayB_SoundPlaySe(0x13);
                OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) =
                    WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsScrollStep, 0, 0x78);
                return;
            }
        } else if (dir == 3) {
            if (g_WifiPlayA_ManualSettingsState.sub < 3)
                g_WifiPlayA_ManualSettingsState.sub++; else {
                WifiPlayB_SoundPlaySe(0x13);
                OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.owner, 56) =
                    WifiPlayB_TaskCreate(0, WifiPlayA_ManualSettingsOnScrollEvent, 0, 0x78);
                return;
            }
        } else {
            mode = 2;
            if (st == 2)
                g_WifiPlayA_ManualSettingsState.st = 3; else if (st == 3)
                    g_WifiPlayA_ManualSettingsState.st = 2; else if (st == 7)
                        g_WifiPlayA_ManualSettingsState.st = 8; else if (st == 8)
                            g_WifiPlayA_ManualSettingsState.st = 7;
            else
                break;
            WifiPlayB_SoundPlaySe(8);
            WifiPlayA_ManualSettingsDrawActionBox();
        }
        break;
    }

    if (mode != 2) {
        WifiPlayB_SoundPlaySe(8);
        if (mode == 0)
            WifiPlayA_ManualSettingsRefreshHighlight();
    }
}
