// FUN_overlay_15__02129320 - readable. matched: src/ov015/FUN_overlay_15__02129320.c
/* Dispatch the selected options menu choice to its target screen. */
#define OV_SELF_02129320
#define OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_3
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenConfirm(void) {
    struct WifiPlayA_Id_02129320_02129320 identity;
    int choice = WifiPlayA_FooterBarGetResult();
    switch (choice) {
    case 0:
        WifiPlayB_SoundPlaySe(7);
        break;
    case 1:
        DwcNvram_UnpackUserId(&identity);
        if (g_WifiPlayA_OptionsState[0] && identity.val == 0) {
            WifiPlayB_SoundPlaySe(9);
            WifiPlayA_FooterBarSetResult(-1);
            return;
        }
        WifiPlayB_SoundPlaySe(6);
        WifiPlayA_OptionsScreenApplyPalette();
        g_WifiPlayA_OptionsState[1] = 1;
        break;
    default:
        return;
    }
    WifiPlayA_SceneSetNext(WifiPlayA_OptionsScreenTransition);
}
