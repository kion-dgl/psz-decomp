// FUN_overlay_15__0212534c - readable. matched: src/ov015/FUN_overlay_15__0212534c.c
/* Create the bottom button banner when the footer mode is enabled. */
#define OV_SELF_0212534C
#define OV015A_V_WIFIPLAYA_SCENEGETBANNERMODES_1
#include "psz_ov015_a.h"

void WifiPlayA_ShowFooterForMode(unsigned int selector) {unsigned int state;WifiPlayA_SceneGetBannerModes(0,&state);if(state==1)WifiPlayA_FooterBarCreate(selector);}
