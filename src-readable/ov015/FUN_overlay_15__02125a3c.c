// FUN_overlay_15__02125a3c - readable. matched: src/ov015/FUN_overlay_15__02125a3c.c
/* Return the last committed character code from the alpha keyboard. */
#define OV_SELF_02125A3C
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_1
#include "psz_ov015_a.h"

unsigned int WifiPlayA_AlphaKbdGetChar(void) { char *object=g_WifiPlayA_AlphaKbdState; return OV_U8_AT(object, 284); }
