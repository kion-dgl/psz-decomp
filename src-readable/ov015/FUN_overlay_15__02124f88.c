// FUN_overlay_15__02124f88 - readable. matched: src/ov015/FUN_overlay_15__02124f88.c
/* Animate the bottom button banner sliding up into view. */
#define OV_SELF_02124F88
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_3
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarSlideInTask(void *task,unsigned unused_data) {
    int x,y;
    WifiPlayB_SpriteGetPos((g_WifiPlayA_FooterBarState)[2],0,&x,&y);
    y-=4;
    WifiPlayA_FooterBarSetY(y);
    if(y<=168) {
        WifiPlayA_FooterBarSetY(168);
        WifiPlayB_TaskSetCallback(task,OV_VPTR(((unsigned int)g_WifiPlayA_FooterBarInputThumb)));
    }
}
