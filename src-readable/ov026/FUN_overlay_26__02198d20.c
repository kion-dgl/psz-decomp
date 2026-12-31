// FUN_overlay_26__02198d20 - readable. matched: src/ov026/FUN_overlay_26__02198d20.c
/* Set an animation event flag bit on the Reyhound actor. */
#define OV_SELF_02198D20
#include "psz_ov026.h"

void EnemyRioh_ReyhoundSetEventBit(EnemyRiohWolfActor *actor, unsigned int bit)
{
    actor->anim_event_flags |= (1u << bit);
}
