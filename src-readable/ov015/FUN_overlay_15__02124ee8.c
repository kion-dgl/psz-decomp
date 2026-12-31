// FUN_overlay_15__02124ee8 - readable. matched: src/ov015/FUN_overlay_15__02124ee8.c
/* Return 1 if the bottom button banner is absent or not closing. */
#define OV_SELF_02124EE8
#include "psz_ov015_a.h"

int WifiPlayA_FooterBarIsIdle(void) {unsigned char *p=g_WifiPlayA_FooterBarState;if(!p)return 1;if(!p[25])return 1;return 0;}
