// FUN_overlay_15__0212e3fc - readable. matched: src/ov015/FUN_overlay_15__0212e3fc.c
/* Play confirm SFX, dismiss dialog, restore palette, and advance save flow. */
#define OV_SELF_0212E3FC
#include "psz_ov015_b.h"

void WifiPlayB_ConfirmSaveSettings(void) {
    if(!WifiPlayB_GetPopupDialogResult()) {
        WifiPlayB_PlaySfx(6);
        WifiPlayB_ClosePopupDialog();
        WifiPlayB_QueueFullPalTransfer((OV015B_U32PPTR((OV015B_SYM_U32_0(g_WifiPlayB_SaveScreenCtx))))[2][3]);
        WifiPlayB_SetNextSceneProc(OV015B_SYM_U32_0(g_WifiPlayB_SaveFinishThumbAddr));
    }
}
