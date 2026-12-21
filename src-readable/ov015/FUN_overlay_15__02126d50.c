// FUN_overlay_15__02126d50 - readable. matched: src/ov015/FUN_overlay_15__02126d50.c
/* Begin closing the numeric soft keyboard and slide rows out. */
#define OV_SELF_02126D50
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_5
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdClose(void) {
    unsigned int **g=g_WifiPlayA_NumKbdState;
    WifiPlayB_SpriteDestroy(OV_VPTR((*g)[22]));
    WifiPlayB_TaskSetCallback(OV_VPTR((*g)[23]),OV_VPTR(((unsigned int)WifiPlayA_NumKbdSlideOutRow4)));
}
