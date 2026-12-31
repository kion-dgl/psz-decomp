// FUN_overlay_26__02198dbc - readable. matched: src/ov026/FUN_overlay_26__02198dbc.c
/* Return whether Reyhound animation event bit 1 flag bit (mask 0x2u) is set. */
#define OV_SELF_02198DBC
#include "psz_ov026.h"

int EnemyRioh_ReyhoundHasEventBit1(EnemyRiohWolfActor *actor)
{
    return (actor->anim_event_flags & 0x2u) != 0;
}
