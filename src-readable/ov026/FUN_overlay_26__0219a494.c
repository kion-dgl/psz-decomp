// FUN_overlay_26__0219a494 - readable. matched: src/ov026/FUN_overlay_26__0219a494.c
/* Clear an animation event flag bit on the Stagg actor. */
#define OV_SELF_0219A494
#include "psz_ov026.h"

void EnemyRioh_StaggClearEventBit(EnemyRiohWolfActor *actor, unsigned int bit)
{
    actor->anim_event_flags &= ~(1u << bit);
}
