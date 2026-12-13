// FUN_overlay_21__0219d2d8 - readable. matched: src/ov021/FUN_overlay_21__0219d2d8.c
/* Start the tentacle submerge animation and hide its model part. */
#define OV_SELF_0219D2D8
#include "psz_ov021.h"

void BossOctoDiablo_TentState09SubmergeEnter(unsigned int *p) {void *child=OV_VPTR(p[1]);p[4]=(OV_PTR(unsigned int *, p[2]))[10];p[5]=0;p[3]=0;ModelPartList_SetPartVisible(child,p[4],1);StageEvent_StartTrack(child,p[4],34,4096,0);}
