// FUN_overlay_28__0219a1b4 - readable. matched: src/ov028/FUN_overlay_28__0219a1b4.c
/* Clear a movement control flag bit on the Bolix actor. */
#define OV_SELF_0219A1B4
#include "psz_ov028.h"

void EnemyParu_BolixClearMoveFlagBit(EnemyParuBolixActor *actor, unsigned int bit_idx)
{
    actor->move_flags &= ~(1u << bit_idx);
}
