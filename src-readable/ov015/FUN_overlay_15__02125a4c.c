// FUN_overlay_15__02125a4c - readable. matched: src/ov015/FUN_overlay_15__02125a4c.c
/* Set configuration flag A on the alphanumeric keyboard. */
#define OV_SELF_02125A4C
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_1
#include "psz_ov015_a.h"

unsigned int WifiPlayA_AlphaKbdSetModeFlagA(unsigned int value) { char *object=g_WifiPlayA_AlphaKbdState; OV_U8_AT(object, 291)=value; return value; }
