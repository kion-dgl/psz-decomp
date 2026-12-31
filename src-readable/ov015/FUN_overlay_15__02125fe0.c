// FUN_overlay_15__02125fe0 - readable. matched: src/ov015/FUN_overlay_15__02125fe0.c
/* Toggle uppercase/lowercase letter bank on the alpha keyboard. */
#define OV_SELF_02125FE0
#define OV015A_V_WIFIPLAYA_ALPHAKBDSWITCHBANK_1
#define OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdToggleCaps(void) {unsigned char *p=g_WifiPlayA_AlphaKbdState;WifiPlayA_AlphaKbdSwitchBank(p[285]==1?0:1);WifiPlayB_SoundPlaySe(1);}
