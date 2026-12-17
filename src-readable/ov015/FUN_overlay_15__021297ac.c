// FUN_overlay_15__021297ac - readable. matched: src/ov015/FUN_overlay_15__021297ac.c
/* Play confirm SFX and transition out of the system-info screen. */
#define OV_SELF_021297AC
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_1
#define OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1
#include "psz_ov015_a.h"

void WifiPlayA_SysInfoScreenExit(void) {if(!WifiPlayA_FooterBarGetResult()){WifiPlayB_SoundPlaySe(6);WifiPlayA_SceneSetNext(OV_VPTR(((unsigned int)g_WifiPlayA_SysInfoReturnScene)));}}
