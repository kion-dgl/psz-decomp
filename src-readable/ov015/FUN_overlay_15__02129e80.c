// FUN_overlay_15__02129e80 - readable. matched: src/ov015/FUN_overlay_15__02129e80.c
/* Confirm or cancel WFC data transfer selection. */
#define OV_SELF_02129E80
#include "psz_ov015_a.h"

void WifiPlayA_TransferConfirmScreenCommit(void) {
    switch (WifiPlayA_FooterBarGetResult()) {
    case 1:
        g_WifiPlayA_TransferConfirmState[1] = 1;
        WifiPlayB_SoundPlaySe(6);
        break;
    case 0:
        g_WifiPlayA_TransferConfirmState[1] = 0;
        WifiPlayB_SoundPlaySe(7);
        break;
    default:
        return;
    }
    WifiPlayA_SceneSetNext(WifiPlayA_TransferStartTask);
}
