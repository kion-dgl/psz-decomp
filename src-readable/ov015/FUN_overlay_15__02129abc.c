// FUN_overlay_15__02129abc - readable. matched: src/ov015/FUN_overlay_15__02129abc.c
/* Handle A/B button selection on the erase-confirm dialog. */
#define OV_SELF_02129ABC
#define OV015A_V_WIFIPLAYA_FOOTERBARSETRESULTIFEMPTY_1
#include "psz_ov015_a.h"

void WifiPlayA_EraseConfirmScreenInput(void) {if(WifiPlayB_InputIsTriggered(1))WifiPlayA_FooterBarSetResultIfEmpty(1);if(WifiPlayB_InputIsTriggered(2))WifiPlayA_FooterBarSetResultIfEmpty(0);}
