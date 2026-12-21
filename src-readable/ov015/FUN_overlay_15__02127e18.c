// FUN_overlay_15__02127e18 - readable. matched: src/ov015/FUN_overlay_15__02127e18.c
/* Store the active scene mode and sub-mode values. */
#define OV_SELF_02127E18
#include "psz_ov015_a.h"

unsigned int WifiPlayA_SceneSetSubModes(unsigned int a,unsigned int b) { unsigned int *state=g_WifiPlayA_SceneState; state[6]=a; state[7]=b; return a; }
