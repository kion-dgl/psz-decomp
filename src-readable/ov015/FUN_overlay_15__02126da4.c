// FUN_overlay_15__02126da4 - readable. matched: src/ov015/FUN_overlay_15__02126da4.c
/* Set configuration flag C on the numeric keyboard. */
#define OV_SELF_02126DA4
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_NumKbdSetModeFlagC(unsigned int value) { char *object=g_WifiPlayA_NumKbdState; OV_U8_AT(object, 104)=value; return value; }
