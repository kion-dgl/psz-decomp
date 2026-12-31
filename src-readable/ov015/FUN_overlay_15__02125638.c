// FUN_overlay_15__02125638 - readable. matched: src/ov015/FUN_overlay_15__02125638.c
/* Load the alternate step sub-BG screen for the current slot. */
#define OV_SELF_02125638
#define OV015A_V_WIFIPLAYA_LOADSUBBGSCREEN_1
#define OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_1
#include "psz_ov015_a.h"

unsigned int WifiPlayA_LoadSubBgAltStep(void) { char *block=WifiPlayB_ConfigGetActiveSlot(); return WifiPlayA_LoadSubBgScreen(OV_U8_AT(block, 244)+5); }
