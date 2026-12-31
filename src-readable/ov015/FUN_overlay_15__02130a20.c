// FUN_overlay_15__02130a20 - readable. matched: src/ov015/FUN_overlay_15__02130a20.c
/* Map A/B button presses to confirm or cancel on the reset-confirm screen. */
#define OV_SELF_02130A20
#include "psz_ov015_b.h"

void WifiPlayB_PollResetConfirmInput(void) {
    if(WifiPlayB_IsKeyTriggered(1))WifiPlayB_SetMenuDecision(1);
    if(WifiPlayB_IsKeyTriggered(2))WifiPlayB_SetMenuDecision(0);
}
