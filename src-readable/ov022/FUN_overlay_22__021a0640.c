// FUN_overlay_22__021a0640 - readable. matched: src/ov022/FUN_overlay_22__021a0640.c
/* Forward a Humilias core state command when the controller is in combined phase. */
#define OV_SELF_021A0640
#include "psz_ov022.h"

void BossMech_CtrlApplyCorePacket(unsigned int *p,void *record)
{
    if(p[2]==p[27] && p[12]) BossMech_CoreApplyStatePacket(OV_VPTR(p[12]),record);
}
