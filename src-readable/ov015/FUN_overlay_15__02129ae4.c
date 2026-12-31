// FUN_overlay_15__02129ae4 - readable. matched: src/ov015/FUN_overlay_15__02129ae4.c
/* Execute erase confirmation or return to options menu. */
#define OV_SELF_02129AE4
#include "psz_ov015_a.h"

void WifiPlayA_EraseConfirmScreenCommit(void) {
    switch (WifiPlayA_FooterBarGetResult()) {
    case 0:
        WifiPlayB_SoundPlaySe(7);
        break;
    case 1:
        WifiPlayB_SoundPlaySe(6);
        g_WifiPlayA_EraseConfirmState = 1;
        break;
    default:
        return;
    }
    WifiPlayA_SceneSetNext(WifiPlayA_ErasePerformReset);
}
