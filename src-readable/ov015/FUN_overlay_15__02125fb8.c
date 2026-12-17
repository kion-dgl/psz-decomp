// FUN_overlay_15__02125fb8 - readable. matched: src/ov015/FUN_overlay_15__02125fb8.c
/* Toggle between standard and symbol banks on the alpha keyboard. */
#define OV_SELF_02125FB8
#define OV015A_V_WIFIPLAYA_ALPHAKBDSWITCHBANK_1
#define OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdToggleSymbols(void) {unsigned char *p=g_WifiPlayA_AlphaKbdState;WifiPlayA_AlphaKbdSwitchBank(p[285]==2?0:2);WifiPlayB_SoundPlaySe(1);}
