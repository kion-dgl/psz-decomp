// FUN_overlay_15__021296e4 - readable. matched: src/ov015/FUN_overlay_15__021296e4.c
/* Configure BG layers and load assets for the system-info screen. */
#define OV_SELF_021296E4
#include "psz_ov015_a.h"

void WifiPlayA_SysInfoScreenEnter(void) {OvVu16 *a = OV015A_REG_BG0CNT_SUB, *b = OV015A_REG_BG0CNT_MAIN;a[0]=(a[0]&~3U)|3;a[1]=(a[1]&~3U)|3;b[0]=(b[0]&~3U)|3;b[1]=(b[1]&~3U)|3;b[2]=(b[2]&~3U)|3;}
