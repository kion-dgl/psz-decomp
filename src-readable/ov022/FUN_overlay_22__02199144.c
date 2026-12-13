// FUN_overlay_22__02199144 - readable. matched: src/ov022/FUN_overlay_22__02199144.c
/* Loop Humilias idle animation and invoke next-action decision logic. */
#define OV_SELF_02199144
#include "psz_ov022.h"

void BossMech_CoreStateIdleUpdate(void *p)
{
    if(BossMech_SubGetAnimId(p)==19&&BossMech_SubIsAnimEnding(p))BossMech_SubPlayAnim(p,16);
    BossMech_CoreDecideFromIdle(p);
}
