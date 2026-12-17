// FUN_overlay_15__021367ac - readable. matched: src/ov015/FUN_overlay_15__021367ac.c
/* Sample keypad buttons and touch-panel input for the current frame. */
#define OV_SELF_021367AC
#include "psz_ov015_b.h"

void WifiPlayB_PollAllInput(void){WifiPlayB_PollKeypadState();WifiPlayB_PollTouchState();}
