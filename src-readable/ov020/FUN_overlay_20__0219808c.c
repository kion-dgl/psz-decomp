// FUN_overlay_20__0219808c - readable. matched: src/ov020/FUN_overlay_20__0219808c.c
/* Lazily initialize default bounds and copy Reyburn's collision box vector into the actor. */
#define OV_SELF_0219808C
#include "psz_ov020.h"

void BossReyburn_InitCollisionBounds(unsigned int *actor_words)
{
    unsigned int guard_bits = g_BossReyburn_BoundsInitGuard;
    if (!(guard_bits & 1)) {
        g_BossReyburn_ActorParams[8] = 409600;
        g_BossReyburn_ActorParams[9] = 409600;
        g_BossReyburn_ActorParams[10] = 409600;
        g_BossReyburn_BoundsInitGuard = guard_bits | 1;
    }
    *OV020_PTR_VEC3(actor_words + 14) = g_BossReyburn_DefaultBoundsVec;
}
