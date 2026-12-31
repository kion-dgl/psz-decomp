// FUN_overlay_26__02198d34 - readable. matched: src/ov026/FUN_overlay_26__02198d34.c
/* Clear an animation event flag bit on the Reyhound actor. */
#define OV_SELF_02198D34
#include "psz_ov026.h"

void EnemyRioh_ReyhoundClearEventBit(EnemyRiohWolfActor *actor, unsigned int bit)
{
    actor->anim_event_flags &= ~(1u << bit);
}
