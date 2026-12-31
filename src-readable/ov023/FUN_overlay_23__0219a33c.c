// FUN_overlay_23__0219a33c - readable. matched: src/ov023/FUN_overlay_23__0219a33c.c
/* Accumulate absolute incoming damage into Mother stagger counters. */
#define OV_SELF_0219A33C
#include "psz_ov023.h"

void EnemyTower_MotherAiOnHit(int *p,const short *amount) {int abs_damage=G9Math_Abs(*amount);p[32]+=abs_damage;p[51]+=abs_damage;}
