// FUN_overlay_15__02126d94 - readable. matched: src/ov015/FUN_overlay_15__02126d94.c
/* Set configuration flag B on the numeric keyboard. */
#define OV_SELF_02126D94
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_NumKbdSetModeFlagB(unsigned int value) { char *object=g_WifiPlayA_NumKbdState; OV_U8_AT(object, 103)=value; return value; }
