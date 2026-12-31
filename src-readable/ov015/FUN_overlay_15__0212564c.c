// FUN_overlay_15__0212564c - readable. matched: src/ov015/FUN_overlay_15__0212564c.c
/* Load the primary step sub-BG screen for the current slot. */
#define OV_SELF_0212564C
#define OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_1
#include "psz_ov015_a.h"

void WifiPlayA_LoadSubBgStep(void) { char *block=WifiPlayB_ConfigGetActiveSlot(); WifiPlayA_LoadSubBgScreen(OV_U8_AT(block, 244)+2); }
