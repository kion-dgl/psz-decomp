// FUN_overlay_15__02125298 - readable. matched: src/ov015/FUN_overlay_15__02125298.c
/* Clear and close the active modal dialog box if open. */
#define OV_SELF_02125298
#define OV015A_V_G_WIFIPLAYA_DIALOGSTATE_1
#include "psz_ov015_a.h"

int WifiPlayA_DialogClose(void) {if(!*g_WifiPlayA_DialogState.f)return 0;WifiPlayB_CanvasClearShared(1);*g_WifiPlayA_DialogState.f=0;return 1;}
