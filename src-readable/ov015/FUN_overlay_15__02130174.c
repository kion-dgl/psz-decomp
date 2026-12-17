// FUN_overlay_15__02130174 - readable. matched: src/ov015/FUN_overlay_15__02130174.c
/* Set up the Wi-Fi connection test screen, start WCM, and queue poll proc. */
#define OV_SELF_02130174
#include "psz_ov015_b.h"

void WifiPlayB_EnterConnTestScene(void){
    unsigned mode;
    g_WifiPlayB_ConnTestState=0;
    WifiPlayB_LoadConnTestBg();
    WifiPlayB_GetUtilityMode(0,&mode);
    if(mode==0)WifiPlayB_DrawHeaderBanner(49,-1,0);
    WifiPlayB_SetFooterGuide(2);
    if(mode==0)WifiPlayB_ClearTopTitle();
    WifiPlayB_DrawSubStatusMsg(44);
    WifiPlayB_ResetMenuChoice(0);
    WifiPlayB_StartWcmConnTest();
    WifiPlayB_SetConnMeterMode(0);
    WifiPlayB_PlaySfx(12);
    WifiPlayB_SetNextSceneProc(WifiPlayB_ConnTestLoopProc);
}
