// FUN_overlay_22__0219ae34 - readable. matched: src/ov022/FUN_overlay_22__0219ae34.c
/* Play a 3D stage SFX at this sub-actor's current world position. */
#define OV_SELF_0219AE34
#include "psz_ov022.h"

void BossMech_SubPlaySfxSelf(char *p,void *value)
{
    StageAudio_PlaySfxAtPos(*OV_PTR(void **, (p+4)),27,value,p+16,1);
}
