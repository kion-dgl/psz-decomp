// FUN_overlay_15__02124f18 - readable. matched: src/ov015/FUN_overlay_15__02124f18.c
/* Mark the bottom button banner input as enabled. */
#define OV_SELF_02124F18
#include "psz_ov015_a.h"

void *WifiPlayA_FooterBarEnable(void) { unsigned char *object=g_WifiPlayA_FooterBarState; object[24]=1; return object; }
