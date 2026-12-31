// FUN_overlay_15__02125430 - readable. matched: src/ov015/FUN_overlay_15__02125430.c
/* Test whether the touch pen hit the standard back-button rectangle. */
#define OV_SELF_02125430
#define OV015A_V_WIFIPLAYA_SCENEGETCURRENT_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_IsTouchInBackButton(void) { return g_WifiPlayA_BackButtonRect[WifiPlayA_SceneGetCurrent()]; }
