// FUN_overlay_28__0219a1a0 - readable. matched: src/ov028/FUN_overlay_28__0219a1a0.c
/* Set a movement control flag bit on the Bolix actor. */
#define OV_SELF_0219A1A0
#include "psz_ov028.h"

void EnemyParu_BolixSetMoveFlagBit(EnemyParuBolixActor *actor, unsigned int bit_idx)
{
    actor->move_flags |= (1u << bit_idx);
}
