// FUN_overlay_15__02127dfc - readable. matched: src/ov015/FUN_overlay_15__02127dfc.c
/* Read the current top and bottom banner display mode flags. */
#define OV_SELF_02127DFC
#define OV015A_V_G_WIFIPLAYA_SCENESTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_SceneGetBannerModes(unsigned int *a,unsigned int *b) {if(a)*a=(OV_PTR(unsigned int *, g_WifiPlayA_SceneState))[4];if(b)*b=(OV_PTR(unsigned int *, g_WifiPlayA_SceneState))[5];}
