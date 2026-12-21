// FUN_overlay_15__02125a60 - readable. matched: src/ov015/FUN_overlay_15__02125a60.c
/* Set configuration flag B on the alphanumeric keyboard. */
#define OV_SELF_02125A60
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_1
#include "psz_ov015_a.h"

unsigned int WifiPlayA_AlphaKbdSetModeFlagB(unsigned int value) { char *object=g_WifiPlayA_AlphaKbdState; OV_U8_AT(object, 292)=value; return value; }
