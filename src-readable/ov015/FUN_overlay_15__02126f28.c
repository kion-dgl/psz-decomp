// FUN_overlay_15__02126f28 - readable. matched: src/ov015/FUN_overlay_15__02126f28.c
/* Slide numeric keyboard bottom row upward and enable input. */
#define OV_SELF_02126F28
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_7
#define OV015A_V_WIFIPLAYA_NUMKBDPOSITIONGROUP_1
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideInRow4(void *task) {
    int x,y;
    WifiPlayB_SpriteGetPos(OV_VPTR((g_WifiPlayA_NumKbdState)[16]),0,&x,&y);
    y-=12;
    if(y>170)WifiPlayA_NumKbdPositionGroup(4,y);
    else  {
        WifiPlayA_NumKbdPositionGroup(4,170);
        WifiPlayA_NumKbdUpdateCursor();
        WifiPlayB_TaskSetCallback(task,OV_VPTR(((unsigned int)g_WifiPlayA_NumKbdInputThumb)));
    }
}
