// FUN_overlay_24__0219a284 - readable. matched: src/ov024/FUN_overlay_24__0219a284.c
/* Construct a Lizard enemy actor with species ID 1, install its vtable, and clear flags. */
#define OV_SELF_0219A284
#include "psz_ov024.h"

void *EnemyGurhacia_LizardActor_Ctor(EnemyGurhaciaActorCommon *actor, unsigned int mgr_owner)
{
    EnemyActor_Ctor(actor, mgr_owner, 1u);
    actor->vtable = g_EnemyGurhacia_LizardActorVtable;
    actor->ext_flags = 0;
    actor->ext_extra = 0;
    return actor;
}
