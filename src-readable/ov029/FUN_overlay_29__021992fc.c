// FUN_overlay_29__021992fc - readable. matched: src/ov029/FUN_overlay_29__021992fc.c
/* Allocate and construct a Korse or Akorse enemy actor. */
#define OV_SELF_021992FC
#include "psz_ov029.h"

void *EnemyArca_KorseCreate(unsigned int actor_id, unsigned int species_id)
{
    void *actor = psz_new(ENEMY_ARCA_KORSE_ACTOR_SIZE);
    if (actor)
        return EnemyArca_KorseCtor(actor, actor_id, species_id);
    return actor;
}
