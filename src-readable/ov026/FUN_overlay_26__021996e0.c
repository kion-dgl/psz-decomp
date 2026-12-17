// FUN_overlay_26__021996e0 - readable. matched: src/ov026/FUN_overlay_26__021996e0.c
/* Construct the Hildegigas actor (kinds 19..21), install vtable, and set variant index. */
#define OV_SELF_021996E0
#include "psz_ov026.h"

void *EnemyRioh_HildegigasCtor(EnemyRiohGorillaActor *actor, unsigned int owner, unsigned int species_kind)
{
    EnemyActor_Ctor(actor, owner, species_kind);
    actor->vtable = g_EnemyRioh_HildegigasActorVtable;
    actor->anim_event_flags = 0;
    actor->variant = OV_S32(species_kind - ENEMY_RIOH_HILDEGIGAS_BASE_KIND);
    return actor;
}
