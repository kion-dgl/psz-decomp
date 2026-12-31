// FUN_overlay_21__0219b834 - readable. matched: src/ov021/FUN_overlay_21__0219b834.c
/* Start the idle-tracking animation track for the tentacle. */
#define OV_SELF_0219B834
#include "psz_ov021.h"

void BossOctoDiablo_TentState02TrackEnter(int *p) {int *parent,*child,index,kind;p[3]=0;p[4]=60;parent=OV_PTR(int *, p[2]);child=OV_PTR(int *, p[1]);index=parent[10];kind=parent[4];p[6]=kind;if(kind==0)StageEvent_StartTrack(child,index,23,4096,0);else if(kind==1)StageEvent_StartTrack(child,index,44,4096,10);}
