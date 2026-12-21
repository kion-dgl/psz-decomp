// FUN_overlay_15__02129904 - readable. matched: src/ov015/FUN_overlay_15__02129904.c
/* Accept A-button dismissal on the erase-notice screen. */
#define OV_SELF_02129904
#include "psz_ov015_a.h"

void WifiPlayA_EraseNoticeScreenInput(void) {if(WifiPlayB_InputIsTriggered(1))WifiPlayA_FooterBarSetResultIfEmpty(0);}
