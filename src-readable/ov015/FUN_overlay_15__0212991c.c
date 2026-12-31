// FUN_overlay_15__0212991c - readable. matched: src/ov015/FUN_overlay_15__0212991c.c
/* Play confirm SFX and transition out of the erase-notice screen. */
#define OV_SELF_0212991C
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_1
#define OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1
#include "psz_ov015_a.h"

void WifiPlayA_EraseNoticeScreenExit(void) {if(!WifiPlayA_FooterBarGetResult()){WifiPlayB_SoundPlaySe(6);WifiPlayA_SceneSetNext(OV_VPTR(((unsigned int)g_WifiPlayA_EraseNoticeReturnScene)));}}
