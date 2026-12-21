// FUN_overlay_21__0219ecb0 - readable. matched: src/ov021/FUN_overlay_21__0219ecb0.c
/* Start the boss roar animation track and play spatial roar audio cue. */
#define OV_SELF_0219ECB0
#include "psz_ov021.h"

void BossOctoDiablo_State18RoarTauntEnter(int **p) {int *c=p[1];BossOctoVec3Arr pos;short xy[2];StageEvent_StartTrack(c,0,7,4096,0);pos=*(BossOctoVec3Arr *)(c+63);SubHud_CalcSpatialAudio(xy,SubHud_GetGlobalContext(),&pos,1);StageAudio_PlayCue(26,14,xy[0],xy[1],4);}
