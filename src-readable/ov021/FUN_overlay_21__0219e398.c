// FUN_overlay_21__0219e398 - readable. matched: src/ov021/FUN_overlay_21__0219e398.c
/* Reset the boss model animation slot upon exiting Charge Sweep. */
#define OV_SELF_0219E398
#include "psz_ov021.h"

void BossOctoDiablo_State12ChargeSweepExit(unsigned int *p) {int i;StageActor_ResetModelAnim(OV_VPTR(p[1]),0,4);for(i=0;i<4;i++) {*(int *)(OV_CPTR(p[3])+i*188+28)=0;*(int *)(OV_CPTR(p[3])+i*188+36)=0;}}
