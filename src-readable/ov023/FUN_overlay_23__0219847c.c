// FUN_overlay_23__0219847c - readable. matched: src/ov023/FUN_overlay_23__0219847c.c
/* Hide the Rappy actor and spawn its drop-in ambush prop effect. */
#define OV_SELF_0219847C
#include "psz_ov023.h"

void EnemyTower_RappyAmbushEnter(int *state_obj)
{
    int *actor_obj = OV_PTR(int *, state_obj[1]);
    int *prop_obj;

    ModelPartList_SetPartVisible(actor_obj, 0, 0);
    G9EnemyPart_SetHitFlag(actor_obj, 0, 0);
    ColliderList_SetSlotActive(actor_obj, 0, 0);
    prop_obj = OV_PTR(int *, HandleTable_ResolveObject(actor_obj, FieldPropMgr_SpawnActor(actor_obj, 1, 0, 0)));
    if (prop_obj) {
        *OV_PTR(EnemyTowerVec3 *, prop_obj + 23) = *OV_PTR(EnemyTowerVec3 *, actor_obj + 14);
        prop_obj[57] |= 65536;
    }
    state_obj[4] = g_EnemyTower_ZeroFx;
    state_obj[3] = 0;
}
