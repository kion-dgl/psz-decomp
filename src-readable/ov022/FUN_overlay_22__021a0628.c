// FUN_overlay_22__021a0628 - readable. matched: src/ov022/FUN_overlay_22__021a0628.c
/* Forward a Chaos state command when the controller is in split phase. */
#define OV_SELF_021A0628
#include "psz_ov022.h"

void BossMech_CtrlApplyChaosPacket(unsigned int *p,void *record)
{
    if(p[2]==p[28] && p[14]) BossMech_ChaosApplyStatePacket(OV_VPTR(p[14]),record);
}
