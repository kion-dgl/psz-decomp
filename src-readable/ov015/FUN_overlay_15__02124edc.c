// FUN_overlay_15__02124edc - readable. matched: src/ov015/FUN_overlay_15__02124edc.c
/* Overwrite the bottom-bar selection index. */
#define OV_SELF_02124EDC
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_1
#include "psz_ov015_a.h"

unsigned int WifiPlayA_FooterBarSetResult(unsigned int value) { char *object=g_WifiPlayA_FooterBarState; object[22]=value; return value; }
