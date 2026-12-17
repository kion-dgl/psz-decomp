// FUN_overlay_15__02128050 - readable. matched: src/ov015/FUN_overlay_15__02128050.c
/* Write the status field inside the WFC connection test context. */
#define OV_SELF_02128050
#include "psz_ov015_a.h"

unsigned int WifiPlayA_ConnTestSetStatus(unsigned int value) { char *object=g_WifiPlayA_ConnTestState; OV_U32_AT(object, 123544)=value; return value; }
