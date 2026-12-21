// FUN_overlay_22__0219f550 - readable. matched: src/ov022/FUN_overlay_22__0219f550.c
/* Deliver a received split/combine anchor packet to the boss stage controller. */
#define OV_SELF_0219F550
#include "psz_ov022.h"

void BossMech_ActorRecvSplitAnchor(void **p,char *record)
{
    if(p[4])BossMech_CtrlApplySplitAnchor(p[4],record+12,record+16,record+20);
}
