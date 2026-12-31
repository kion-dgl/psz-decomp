// FUN_overlay_22__0219a130 - readable. matched: src/ov022/FUN_overlay_22__0219a130.c
/* Return nonzero when this sub-actor's current animation track has reached its end. */
#define OV_SELF_0219A130
#include "psz_ov022.h"

unsigned int BossMech_SubIsAnimEnding(void **self)
{
    return StageEvent_IsTrackEnding(self[1],*OV_PTR(unsigned int *, self[3]));
}
