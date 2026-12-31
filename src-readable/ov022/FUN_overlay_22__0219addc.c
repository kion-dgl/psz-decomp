// FUN_overlay_22__0219addc - readable. matched: src/ov022/FUN_overlay_22__0219addc.c
/* Play a stage audio cue at the local player's position (or sub-actor fallback). */
#define OV_SELF_0219ADDC
#include "psz_ov022.h"

void BossMech_SubPlayCueAtPlayer(int *p,int kind)
{
    BossMechVec3 v=*(BossMechVec3 *)(p+4),tmp;
    int *g=g_LocalPlayerActor;
    if(g) {
        vec3_set(&tmp,g[45],g[46],g[47]);
        v=tmp;
    }
    StageAudio_PlayCueAtPos(OV_VPTR(p[1]),27,kind,&v,1);
}
