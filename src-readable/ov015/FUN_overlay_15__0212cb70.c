// FUN_overlay_15__0212cb70 - readable. matched: src/ov015/FUN_overlay_15__0212cb70.c
/* Accept A-button dismissal on the WFC error screen. */
#define OV_SELF_0212CB70
#include "psz_ov015_a.h"

void WifiPlayA_ErrorScreenInput(void) {if(WifiPlayB_InputIsTriggered(1))WifiPlayA_FooterBarSetResultIfEmpty(0);}
