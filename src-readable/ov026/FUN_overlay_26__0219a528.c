// FUN_overlay_26__0219a528 - readable. matched: src/ov026/FUN_overlay_26__0219a528.c
/* Return whether Stagg animation event bit 1 flag bit (mask 0x2u) is set. */
#define OV_SELF_0219A528
#include "psz_ov026.h"

int EnemyRioh_StaggHasEventBit1(EnemyRiohWolfActor *actor)
{
    return (actor->anim_event_flags & 0x2u) != 0;
}
