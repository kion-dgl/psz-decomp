// FUN_overlay_21__0219b7d8 - readable. matched: src/ov021/FUN_overlay_21__0219b7d8.c
/* Enable the tentacle's hit flag upon exiting the emerge state. */
#define OV_SELF_0219B7D8
#include "psz_ov021.h"

void BossOctoDiablo_TentState01EmergeExit(void **p) { void *owner=p[1]; unsigned int *child=p[2]; G9EnemyPart_SetHitFlag(owner,child[11],1); G9EnemyPart_SetHitFlag(owner,child[12],1); }
