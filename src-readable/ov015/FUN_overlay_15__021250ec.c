// FUN_overlay_15__021250ec - readable. matched: src/ov015/FUN_overlay_15__021250ec.c
/* Animate the bottom button banner sliding off the bottom edge. */
#define OV_SELF_021250EC
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_3
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarSlideOutTask(void *task,unsigned unused_data) {
    int x,y;
    WifiPlayB_SpriteGetPos((g_WifiPlayA_FooterBarState)[2],0,&x,&y);
    y+=4;
    WifiPlayA_FooterBarSetY(y);
    if(y>=192)WifiPlayB_TaskSetCallback(task,OV_VPTR(((unsigned int)WifiPlayA_FooterBarCleanupTask)));
}
