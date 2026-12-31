// FUN_overlay_15__0212a488 - readable. matched: src/ov015/FUN_overlay_15__0212a488.c
/* Record transfer completion status and play result SFX. */
#define OV_SELF_0212A488
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_1
#include "psz_ov015_a.h"

void WifiPlayA_TransferOnComplete(int mode) {
    WifiPlayB_SoundStopAll();
    if(!mode) {
        *g_WifiPlayA_TransferStatus=1;
        WifiPlayB_SoundPlaySe(16);
    }
    else {
        *g_WifiPlayA_TransferStatus=2;
        WifiPlayB_SoundPlaySe(18);
    }
    WifiPlayA_ConnTestSetStatus(0);
    WifiPlayA_SceneSetNext(OV_VPTR(((unsigned int)g_WifiPlayA_TransferDoneScene)));
}
