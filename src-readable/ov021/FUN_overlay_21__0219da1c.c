// FUN_overlay_21__0219da1c - readable. matched: src/ov021/FUN_overlay_21__0219da1c.c
/* Play the boss idle animation track if it is not already active. */
#define OV_SELF_0219DA1C
#include "psz_ov021.h"

void BossOctoDiablo_State02IdleEnter(unsigned int *p) {void *child=OV_VPTR(p[1]);if(StageEventCtrl_GetTrackId(child,0)!=1)StageEvent_StartTrack(child,0,1,4096,0);p[3]=0;}
