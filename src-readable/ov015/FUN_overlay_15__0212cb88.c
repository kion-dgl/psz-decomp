// FUN_overlay_15__0212cb88 - readable. matched: src/ov015/FUN_overlay_15__0212cb88.c
/* Play confirm SFX and transition out of the WFC error screen. */
#define OV_SELF_0212CB88
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_1
#define OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1
#include "psz_ov015_a.h"

void WifiPlayA_ErrorScreenExit(void) {if(!WifiPlayA_FooterBarGetResult()){WifiPlayB_SoundPlaySe(6);WifiPlayA_SceneSetNext(OV_VPTR(((unsigned int)g_WifiPlayA_ErrorDefaultReturnScene)));}}
