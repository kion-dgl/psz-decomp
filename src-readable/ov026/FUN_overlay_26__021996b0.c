// FUN_overlay_26__021996b0 - readable. matched: src/ov026/FUN_overlay_26__021996b0.c
/* Allocate and construct a Hildegigas actor instance. */
#define OV_SELF_021996B0
#include "psz_ov026.h"

void *EnemyRioh_HildegigasCreate(unsigned int owner, unsigned int species_kind)
{
    void *actor = psz_new(ENEMY_RIOH_HILDEGIGAS_ACTOR_SIZE);
    if (actor)
        return EnemyRioh_HildegigasCtor(actor, owner, species_kind);
    return actor;
}
