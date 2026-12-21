// FUN_overlay_15__02126d74 - readable. matched: src/ov015/FUN_overlay_15__02126d74.c
/* Return the last committed character code from the numeric keyboard. */
#define OV_SELF_02126D74
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_NumKbdGetChar(void) { char *object=g_WifiPlayA_NumKbdState; return OV_U8_AT(object, 96); }
