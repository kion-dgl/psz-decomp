// FUN_overlay_22__02199930 - readable. matched: src/ov022/FUN_overlay_22__02199930.c
/* Release the charge collider and reset the Humilias model animation on rush exit. */
#define OV_SELF_02199930
#include "psz_ov022.h"

void BossMech_CoreStateRushExit(void **p)
{
    BossMech_SubReleaseCollider(p);
    StageActor_ResetModelAnim(p[1],*OV_PTR(unsigned int *, p[3]),4);
}
