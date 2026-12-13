// FUN_overlay_24__0219ab34 - readable. matched: src/ov024/FUN_overlay_24__0219ab34.c
/* Construct a Vulture enemy actor with species ID 2, install its vtable, and clear flags. */
#define OV_SELF_0219AB34
#include "psz_ov024.h"

void *EnemyGurhacia_VultureActor_Ctor(EnemyGurhaciaActorCommon *actor, unsigned int mgr_owner)
{
    EnemyActor_Ctor(actor, mgr_owner, 2u);
    actor->vtable = g_EnemyGurhacia_VultureActorVtable;
    actor->ext_flags = 0;
    return actor;
}
