// FUN_overlay_15__0212f384 - readable. matched: src/ov015/FUN_overlay_15__0212f384.c
/* Allocate slot-select state, load assets, draw icons, and start menu loop. */
#define OV_SELF_0212F384
#include "psz_ov015_b.h"

void WifiPlayB_EnterSlotSelectScene(void){
    unsigned char *state=OV_U8PTR(WifiPlayB_HeapCalloc(32,4));
    g_WifiPlayB_SlotMenuCtx[1]=state;
    state[29]=0;
    WifiPlayB_LoadSlotSelectBg();
    WifiPlayB_SetTopTitleId(1);
    WifiPlayB_DrawHeaderBanner(47,-1,0);
    WifiPlayB_SetFooterGuide(0);
    WifiPlayB_CreateSlotStatusIcons();
    WifiPlayB_UpdateSlotCursorRect();
    WifiPlayB_SetNextSceneProc(OV015B_SYM_VPTR(g_WifiPlayB_SlotMenuLoopThumbAddr));
}
