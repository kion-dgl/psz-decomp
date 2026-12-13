// FUN_overlay_20__0219cc90 - readable. matched: src/ov020/FUN_overlay_20__0219cc90.c
/* Start the landing flight animation and build the descent spline path. */
#define OV_SELF_0219CC90
#include "psz_ov020.h"

void BossReyburn_LandingEnter(int *self) { int *owner=OV_PTR(int *, self[1]);int *data=OV_PTR(int *, (self[2]+ 48));BossReyburnVec3 v;if(StageEventCtrl_GetTrackId(owner,0)!=18)StageEvent_StartTrack(owner,0,18,4096,10);v.x=data[9];v.y=0;v.z=data[10];*(BossReyburnVec3 *)(self+6)=v;BossReyburn_LandingBuildSpline(self);self[3]=0; }
