// FUN_overlay_22__0219a0f4 - readable. matched: src/ov022/FUN_overlay_22__0219a0f4.c
/* Start an animation track on this sub-actor's model slot at normal playback speed. */
#define OV_SELF_0219A0F4
#include "psz_ov022.h"

void BossMech_SubPlayAnim(void **p,unsigned int mode)
{
    StageEvent_StartTrack(p[1],*OV_PTR(unsigned int *, p[3]),mode,0x1000,0);
}
