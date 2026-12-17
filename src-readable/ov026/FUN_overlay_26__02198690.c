// FUN_overlay_26__02198690 - readable. matched: src/ov026/FUN_overlay_26__02198690.c
/* Allocate and construct a Usanny actor instance. */
#define OV_SELF_02198690
#include "psz_ov026.h"

void *EnemyRioh_UsannyCreate(unsigned int owner, unsigned int species_kind)
{
    void *actor = psz_new(ENEMY_RIOH_USANNY_ACTOR_SIZE);
    if (actor)
        return EnemyRioh_UsannyCtor(actor, owner, species_kind);
    return actor;
}
