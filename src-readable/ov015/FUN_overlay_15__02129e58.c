// FUN_overlay_15__02129e58 - readable. matched: src/ov015/FUN_overlay_15__02129e58.c
/* Handle A/B button selection on the transfer-confirm dialog. */
#define OV_SELF_02129E58
#define OV015A_V_WIFIPLAYA_FOOTERBARSETRESULTIFEMPTY_1
#include "psz_ov015_a.h"

void WifiPlayA_TransferConfirmScreenInput(void) {if(WifiPlayB_InputIsTriggered(1))WifiPlayA_FooterBarSetResultIfEmpty(1);if(WifiPlayB_InputIsTriggered(2))WifiPlayA_FooterBarSetResultIfEmpty(0);}
