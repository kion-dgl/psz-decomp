// FUN_overlay_15__0211fdfc - readable. matched: src/ov015/FUN_overlay_15__0211fdfc.c
/* Return 1 if bit 4 of the AOSS capability flags is set. */
#define OV_SELF_0211FDFC
#include "psz_ov015_a.h"

int WifiPlayA_AossHasFlagBit4(unsigned int value) { int set=0; if(value&16) set=1; return set; }
