// FUN_overlay_21__0219b68c - readable. matched: src/ov021/FUN_overlay_21__0219b68c.c
/* Set the four mode-dependent tentacle tuning parameters for Phase 1 or Phase 2. */
#define OV_SELF_0219B68C
#include "psz_ov021.h"

void BossOctoDiablo_TentacleSetTuningMode(unsigned int *p,int mode) {if(mode==0){p[13]=7;p[14]=7;p[15]=2;p[16]=g_BossOctoDiablo_FxParam_021a1318;}else if(mode==1){p[13]=10;p[14]=6;p[15]=2;p[16]=g_BossOctoDiablo_FxZero;}}
