// FUN_overlay_22__0219ad70 - readable. matched: src/ov022/FUN_overlay_22__0219ad70.c
/* Play a 3D stage audio cue at this sub-actor's current world position. */
#define OV_SELF_0219AD70
#include "psz_ov022.h"

void BossMech_SubPlayCueSelf(char *p,void *value)
{
    StageAudio_PlayCueAtPos(*OV_PTR(void **, (p+4)),27,value,p+16,1);
}
