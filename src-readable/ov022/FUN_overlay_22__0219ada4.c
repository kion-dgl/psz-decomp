// FUN_overlay_22__0219ada4 - readable. matched: src/ov022/FUN_overlay_22__0219ada4.c
/* Project a world position to stereo pan/volume and play a stage audio cue. */
#define OV_SELF_0219ADA4
#include "psz_ov022.h"

void BossMech_PlaySpatialCue(void *unused,int event,int mode,const void *position)
{
    short xy[2];
    SubHud_CalcSpatialAudio(xy,SubHud_GetGlobalContext(),position,1);
    StageAudio_PlayCue(event,mode,xy[0],xy[1],-1);
}
