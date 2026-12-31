// FUN_overlay_15__02127df0 - readable. matched: src/ov015/FUN_overlay_15__02127df0.c
/* Store the top and bottom banner display mode flags. */
#define OV_SELF_02127DF0
#include "psz_ov015_a.h"

unsigned int WifiPlayA_SceneSetBannerModes(unsigned int a,unsigned int b) { unsigned int *state=g_WifiPlayA_SceneState; state[4]=a; state[5]=b; return a; }
