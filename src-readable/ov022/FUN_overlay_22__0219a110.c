// FUN_overlay_22__0219a110 - readable. matched: src/ov022/FUN_overlay_22__0219a110.c
/* Return the currently playing animation track ID for this sub-actor's model slot. */
#define OV_SELF_0219A110
#include "psz_ov022.h"

unsigned int BossMech_SubGetAnimId(void **self)
{
    return StageEventCtrl_GetTrackId(self[1],*OV_PTR(unsigned int *, self[3]));
}
