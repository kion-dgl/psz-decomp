// FUN_overlay_18__021226e4 - readable. matched: src/ov018/FUN_overlay_18__021226e4.c
/* Transition the 2D backdrop preview state machine to its idle state (4). */
#define OV_SELF_021226E4
#include "psz_ov018.h"

void WirelessMenu_BackdropSetIdle(int *backdrop)
{
    backdrop[2] = 4;
}
