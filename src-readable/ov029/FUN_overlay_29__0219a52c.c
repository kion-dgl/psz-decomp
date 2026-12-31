// FUN_overlay_29__0219a52c - readable. matched: src/ov029/FUN_overlay_29__0219a52c.c
/* Construct an Arkzein actor and initialize its missile and homing orb slots. */
#define OV_SELF_0219A52C
#include "psz_ov029.h"

char *EnemyArca_ArkzeinCtor(char *actor_mem, int actor_id, int species_id)
{
    char *cursor;
    char *limit;

    EnemyActor_Ctor(actor_mem, actor_id, species_id);
    OV_U32_AT(actor_mem, 0) = OV029_PTR_U32(g_EnemyArca_ArkzeinActorVt);
    cursor = actor_mem + 212;
    limit = actor_mem + 284;
    do {
        EnemyArca_ArkzeinMissileSlotCtor(cursor);
        cursor += 24;
    } while (cursor < limit);
    cursor = limit;
    limit = actor_mem + 324;
    do {
        EnemyArca_ArkzeinOrbSlotCtor(cursor);
        cursor += 40;
    } while (cursor < limit);
    return actor_mem;
}
