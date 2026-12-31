// FUN_overlay_21__021990dc - readable. matched: src/ov021/FUN_overlay_21__021990dc.c
/* Toggle weakpoint part slot 2 and complementary armor slot 0 hit flags. */
#define OV_SELF_021990DC
#include "psz_ov021.h"

void BossOctoDiablo_SetCoreHitFlags(void *p,unsigned int enabled) { G9EnemyPart_SetHitFlag(p,2,enabled); G9EnemyPart_SetHitFlag(p,0,enabled==0); }
