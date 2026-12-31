// FUN_overlay_22__021a0610 - readable. matched: src/ov022/FUN_overlay_22__021a0610.c
/* Forward a Mobius state command when the controller is in split phase. */
#define OV_SELF_021A0610
#include "psz_ov022.h"

void BossMech_CtrlApplyMobiusPacket(unsigned int *p,void *record)
{
    if(p[2]==p[28] && p[13]) BossMech_MobiusApplyStatePacket(OV_VPTR(p[13]),record);
}
