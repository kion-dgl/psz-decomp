// FUN_overlay_21__0219e790 - readable. matched: src/ov021/FUN_overlay_21__0219e790.c
/* Initialize vortex spin state counters, distance, and active flags. */
#define OV_SELF_0219E790
#include "psz_ov021.h"

void BossOctoDiablo_State16VortexSpinEnter(unsigned int *p) {int i;p[4]=(OV_PTR(unsigned int *, p[1]))[59];p[3]=0;for(i=0;i<4;i++)((unsigned int *)(p[4]+i*188))[7]=1;p[6]=~0U;p[5]=~0U;p[9]=g_BossOctoDiablo_FxZero;(OV_PTR(unsigned short *, p))[14]=0;p[8]=0;}
