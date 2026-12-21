// FUN_overlay_15__02129794 - readable. matched: src/ov015/FUN_overlay_15__02129794.c
/* Accept A-button dismissal on the system-info screen. */
#define OV_SELF_02129794
#include "psz_ov015_a.h"

void WifiPlayA_SysInfoScreenInput(void) {if(WifiPlayB_InputIsTriggered(1))WifiPlayA_FooterBarSetResultIfEmpty(0);}
