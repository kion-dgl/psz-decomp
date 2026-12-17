// FUN_overlay_21__0219cf80 - readable. matched: src/ov021/FUN_overlay_21__0219cf80.c
/* Initialize wave attack counters, reset direction vector, and start the wave track. */
#define OV_SELF_0219CF80
#include "psz_ov021.h"

void BossOctoDiablo_TentState08WaveEnter(int *p) {int *parent=OV_PTR(int *, p[2]),*child=OV_PTR(int *, p[1]);p[4]=parent[10];p[5]=parent[2];p[7]=-1;p[6]=-1;*(BossOctoVec3Arr *)(p+8)=*(BossOctoVec3Arr *)g_BossOctoDiablo_ZeroVecRaw;*(BossOctoVec3Arr *)(p+11)=*(BossOctoVec3Arr *)g_BossOctoDiablo_ZeroVecRaw;p[3]=0;StageEvent_StartTrack(child,p[4],55,4096,0);p[14]=0;}
