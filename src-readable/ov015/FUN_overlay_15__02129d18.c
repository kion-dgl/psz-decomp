// FUN_overlay_15__02129d18 - readable. matched: src/ov015/FUN_overlay_15__02129d18.c
/* Advance the 120-frame notice timer and transition when elapsed. */
#define OV_SELF_02129D18
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_1
#include "psz_ov015_a.h"

void WifiPlayA_TimedNoticeScreenTick(void) {unsigned char *p=g_WifiPlayA_TimedNoticeTimer;++*p;if(*p>=120)WifiPlayA_SceneSetNext(OV_VPTR(g_WifiPlayA_TimedNoticeReturnScene));}
