// FUN_overlay_15__0212d190 - readable. matched: src/ov015/FUN_overlay_15__0212d190.c
/* Activate or toggle the selected manual connection setting item. */
#define OV_SELF_0212D190
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_4
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsActivateItem(unsigned int item)
{
    if (!WifiPlayA_ManualSettingsIsItemEnabled(item)) {
        WifiPlayB_SoundPlaySe(9);
        return;
    }
    switch (item) {
    case 2:
    case 3:
        WifiPlayB_SoundPlaySe(6);
        WifiPlayA_ManualSettingsSetAutoFlag(((item - 2) ^ 1) ? 1 : 0);
        return;
    case 7:
    case 8:
        WifiPlayB_SoundPlaySe(6);
        WifiPlayA_ManualSettingsSetSubMode(((item - 7) ^ 1) ? 1 : 0);
        return;
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    default:
        g_WifiPlayA_ManualSettingsState[2][0x40] = (unsigned char)item;
        if (item - 11 <= 1u) {
            WifiPlayA_ManualSettingsSyncActionIcon();
            if (!WifiPlayA_ManualSettingsValidateConfig()) {
                WifiPlayB_SoundPlaySe(9);
                WifiPlayB_PopupShow(6, 1, 1, -1, 0);
                WifiPlayA_SceneSetNext(WifiPlayA_ManualSettingsCommitAndExit);
                return;
            }
            if (item == 11) WifiPlayB_SoundPlaySe(6);
            else WifiPlayB_SoundPlaySe(14);
        } else if (item == 13) {
            WifiPlayA_ManualSettingsSyncActionIcon();
            WifiPlayB_SoundPlaySe(7);
        } else {
            WifiPlayB_SoundPlaySe(6);
            WifiPlayA_ManualSettingsSetToggleOam(0, 1, WifiPlayA_ManualSettingsFindVisibleRow(g_WifiPlayA_ManualToggleOffsets[item]));
            WifiPlayA_ManualSettingsUpdateScrollOam();
        }
        WifiPlayB_ScrollbarSync();
        WifiPlayA_SceneSetNext(WifiPlayA_ManualSettingsScrollAnim);
    }
}
