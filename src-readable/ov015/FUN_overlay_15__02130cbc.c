// FUN_overlay_15__02130cbc - readable. matched: src/ov015/FUN_overlay_15__02130cbc.c
/* Cancel transfer scan when B is pressed or the DS lid is closed. */
#define OV_SELF_02130CBC
#include "psz_ov015_b.h"

void WifiPlayB_PollTransferScanInput(void) {
    if(WifiPlayB_IsKeyTriggered(2)) {
        WifiPlayB_SetMenuDecision(0);
        return;
    }
    if(WifiPlayB_IsLidClosed())WifiPlayB_SetMenuDecision(0);
}
