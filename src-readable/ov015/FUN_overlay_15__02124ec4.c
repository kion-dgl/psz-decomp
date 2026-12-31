// FUN_overlay_15__02124ec4 - readable. matched: src/ov015/FUN_overlay_15__02124ec4.c
/* Set the bottom-bar selection index if none has been chosen yet. */
#define OV_SELF_02124EC4
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_2
#include "psz_ov015_a.h"

unsigned int WifiPlayA_FooterBarSetResultIfEmpty(unsigned int value) { signed char *object=g_WifiPlayA_FooterBarState; if(object[22]==-1) object[22]=value; return value; }
