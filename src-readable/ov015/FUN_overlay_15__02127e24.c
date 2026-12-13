// FUN_overlay_15__02127e24 - readable. matched: src/ov015/FUN_overlay_15__02127e24.c
/* Read the active scene mode and sub-mode values. */
#define OV_SELF_02127E24
#include "psz_ov015_a.h"

void WifiPlayA_SceneGetSubModes(unsigned int *a,unsigned int *b) {if(a)*a=g_WifiPlayA_SceneState[6];if(b)*b=g_WifiPlayA_SceneState[7];}
