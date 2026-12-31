// FUN_overlay_22__0219a140 - readable. matched: src/ov022/FUN_overlay_22__0219a140.c
/* Return nonzero if this sub-actor's animation track is within the given frame step. */
#define OV_SELF_0219A140
#include "psz_ov022.h"

unsigned int BossMech_SubIsAnimFrame(void **self,unsigned int value)
{
    return StageEvent_IsFrameInStep(self[1],*OV_PTR(unsigned int *, self[3]),value);
}
