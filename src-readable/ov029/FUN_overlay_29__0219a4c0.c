// FUN_overlay_29__0219a4c0 - readable. matched: src/ov029/FUN_overlay_29__0219a4c0.c
/* Allocate and construct an Arkzein or Arkzein R enemy actor. */
#define OV_SELF_0219A4C0
#include "psz_ov029.h"

void *EnemyArca_ArkzeinCreate(unsigned int actor_id, unsigned int species_id)
{
    void *actor = psz_new(ENEMY_ARCA_ARKZEIN_ACTOR_SIZE);
    if (actor)
        return EnemyArca_ArkzeinCtor(actor, actor_id, species_id);
    return actor;
}
