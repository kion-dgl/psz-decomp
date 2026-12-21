// FUN_overlay_15__02125a10 - readable. matched: src/ov015/FUN_overlay_15__02125a10.c
/* Begin closing the alphanumeric soft keyboard and slide rows out. */
#define OV_SELF_02125A10
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_4
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdClose(void) {void ***g=g_WifiPlayA_AlphaKbdState;WifiPlayB_SpriteDestroy((*g)[69]);WifiPlayB_TaskSetCallback((*g)[70],OV_VPTR(((unsigned int)WifiPlayA_AlphaKbdSlideOutRow4)));}
