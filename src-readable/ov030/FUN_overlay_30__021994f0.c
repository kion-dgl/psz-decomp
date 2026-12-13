// FUN_overlay_30__021994f0 - readable. matched: src/ov030/FUN_overlay_30__021994f0.c
/* Construct a Phobos actor, configure blade parts and guard flag, and allocate boomerang blade state. */
#define OV_SELF_021994F0
#include "psz_ov030.h"

void *EnemyShrine_PhobosActorCtor(EnemyShrinePhobosActor *actor, unsigned int manager, unsigned int species_id)
{
    EnemyActor_Ctor(actor, manager, species_id);
    actor->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosActorVtable);
    actor->blade = 0;
    ModelPartList_SetPartVisible(actor, 2, 1);
    ModelPartList_SetPartVisible(actor, 1, 0);
    StageEvent_StartTrack(actor, 3, 11, ENEMY_SHRINE_FX_ONE, 0);
    G9EnemyPart_SetGuardFlag(actor, 1, 1);
    EnemyShrine_PhobosBladeAlloc(actor);
    return actor;
}
