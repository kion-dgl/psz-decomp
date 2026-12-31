// FUN_overlay_21__0219a438 - readable. matched: src/ov021/FUN_overlay_21__0219a438.c
/* Disable hit flags on all 15 boss body parts and mark the defeat flag. */
#define OV_SELF_0219A438
#include "psz_ov021.h"

void BossOctoDiablo_AiDisablePartHits(char *p) { int i; for(i=0;i<15;i++)G9EnemyPart_SetHitFlag(OV_VPTR_AT(p, 4),i,0); OV_U32_AT(p, 0xf4)=1; }
