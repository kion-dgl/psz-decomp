// FUN_overlay_22__0219ad88 - readable. matched: src/ov022/FUN_overlay_22__0219ad88.c
/* Play a 3D stage audio cue at an explicit world position. */
#define OV_SELF_0219AD88
#include "psz_ov022.h"

void BossMech_SubPlayCueAt(void **p,void *a,void *b)
{
    StageAudio_PlayCueAtPos(p[1],27,a,b,1);
}
