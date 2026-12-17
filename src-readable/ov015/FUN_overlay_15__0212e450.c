// FUN_overlay_15__0212e450 - readable. matched: src/ov015/FUN_overlay_15__0212e450.c
/* Load save-screen graphics, write active profile to NVRAM, and queue wait proc. */
#define OV_SELF_0212E450
#include "psz_ov015_b.h"

void WifiPlayB_BeginSaveProfile(void){
    WifiPlayB_LoadSaveScreenBg();
    WifiPlayB_ClearTopTitle();
    WifiPlayB_CommitActiveProfile();
    WifiPlayB_SetNextSceneProc(WifiPlayB_SaveConfirmWaitProc);
}
