// FUN_overlay_15__02127e5c - readable. matched: src/ov015/FUN_overlay_15__02127e5c.c
/* Test whether any requested option flag bits are set. */
#define OV_SELF_02127E5C
#define OV015A_V_G_WIFIPLAYA_SCENESTATE_1
#include "psz_ov015_a.h"

int WifiPlayA_SceneHasOptionMask(unsigned int mask) { return (mask&((OV_PTR(unsigned int *, g_WifiPlayA_SceneState))[2]>>4))!=0; }
