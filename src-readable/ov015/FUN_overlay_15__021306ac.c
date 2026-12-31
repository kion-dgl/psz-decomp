// FUN_overlay_15__021306ac - readable. matched: src/ov015/FUN_overlay_15__021306ac.c
/* Wait for fades to finish, open the mode-indexed result dialog, and advance. */
#define OV_SELF_021306AC
#include "psz_ov015_b.h"

void WifiPlayB_ShowSetupResultDialog(void){
    WifiPlayB_021306AC_Messages messages=*(WifiPlayB_021306AC_Messages *)OV_U32(g_WifiPlayB_SetupResultMsgIds);
    unsigned mode;
    if(WifiPlayB_IsScreenFading(1))return;
    if(WifiPlayB_IsScreenFading(0))return;
    WifiPlayB_GetUtilityMode(0,&mode);
    WifiPlayB_OpenPopupDialog(messages.entries[mode],1,1,-1,0);
    WifiPlayB_SetNextSceneProc(WifiPlayB_SetupResultDialogProc);
}
