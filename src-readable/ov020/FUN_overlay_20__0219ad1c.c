// FUN_overlay_20__0219ad1c - readable. matched: src/ov020/FUN_overlay_20__0219ad1c.c
/* Switch to ground death animation and reset the post-death dissolve timer. */
#define OV_SELF_0219AD1C
#include "psz_ov020.h"

void BossReyburn_DeathBeginGround(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,9,4096,0);p[8]=0;p[9]=g_BossReyburn_ZeroFx;}
