// FUN_overlay_26__0219a518 - readable. matched: src/ov026/FUN_overlay_26__0219a518.c
/* Test Stagg animation event bit 0 flag bit (mask 1u). */
#define OV_SELF_0219A518
#include "psz_ov026.h"

int EnemyRioh_StaggHasEventBit0(EnemyRiohWolfActor *actor)
{
    if (actor->anim_event_flags & 1u)
        return 1;
    return 0;
}
