// FUN_overlay_21__0219f44c - readable. matched: src/ov021/FUN_overlay_21__0219f44c.c
/* Start the grab-miss recovery animation track. */
#define OV_SELF_0219F44C
#include "psz_ov021.h"

void BossOctoDiablo_State08GrabRecoverEnter(unsigned int *p) { StageEvent_StartTrack(OV_VPTR(p[1]),0,14,0x1000,0); p[3]=0; p[4]=0; }
