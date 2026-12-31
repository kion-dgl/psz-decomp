// FUN_overlay_29__02198afc - readable. matched: src/ov029/FUN_overlay_29__02198afc.c
/* Spawn a Finjer species-specific sub-resource projectile effect and bind its handle. */
#define OV_SELF_02198AFC
#include "psz_ov029.h"

void EnemyArca_FinjerSpawnSpeciesFx(EnemyArcaFinjerActor *actor)
{
    EnemyArcaProjDesc desc;
    int slot = HandleTable_FindFreeSlot(actor);
    if (slot != ENEMY_ARCA_HANDLE_NONE) {
        unsigned short *sub_res = EnemyResourceCache_GetSubResource(g_EnemyArca_EnemyResourceCache, **actor->species_info, 0);
        int field_idx;
        void *spawned;
        G10_ProjDescInit(&desc);
        desc.hdr[0] = sub_res[0];
        desc.hdr[1] = sub_res[1];
        for (field_idx = 0; field_idx < 5; field_idx++)
            desc.hdr[field_idx + 2] = sub_res[field_idx + 2];
        desc.owner_id = actor->actor_id;
        desc.pos = actor->pos;
        desc.flags |= 0x20000u;
        desc.flags |= 0x10000u;
        desc.flags &= ~2u;
        spawned = G10_ProjSpawnObject(&desc, 0, 0);
        if (spawned)
            HandleTable_BindSlot(actor, spawned, slot, 0);
    }
}
