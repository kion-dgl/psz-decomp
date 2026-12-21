// FUN_overlay_22__021a06e8 - readable. matched: src/ov022/FUN_overlay_22__021a06e8.c
/* Return the controller's intro phase state pointer as the initial stage state. */
#define OV_SELF_021A06E8
#include "psz_ov022.h"

int BossMech_CtrlGetInitialPhase(int *p)
{
    return p[25];
}
