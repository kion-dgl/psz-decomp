// FUN_overlay_23__0219cd64 - readable. matched: src/ov023/FUN_overlay_23__0219cd64.c
/* Spawn and track the Mother aura-burst effect until track finishes. */
#define OV_SELF_0219CD64
#include "psz_ov023.h"

void EnemyTower_MotherBurstUpdate(int *state_obj)
{
    EnemyTowerJointFrame joint_frame;
    void *actor_obj = OV_VPTR(state_obj[1]);
    int *prop_obj;
    void *model_slot;

    if (StageEvent_IsTrackEmpty(actor_obj, 0))
        StageStateMachine_QueueDefault(OV_VPTR(state_obj[2]));
    if (OV_U32(state_obj[3]) == g_EnemyTower_InvalidPropHandle)
        state_obj[3] = FieldPropMgr_SpawnActor(actor_obj, 1, 0, 0);
    prop_obj = OV_PTR(int *, HandleTable_ResolveObject(actor_obj, state_obj[3]));
    if (prop_obj) {
        model_slot = G9Actor_GetModelSlot(actor_obj, 0);
        if (model_slot && G10_ModelGetJointTransform(model_slot, 17, joint_frame.matrix43, 0)) {
            joint_frame.position.x = joint_frame.matrix43[9];
            joint_frame.position.y = joint_frame.matrix43[10];
            joint_frame.position.z = joint_frame.matrix43[11];
            *OV_PTR(EnemyTowerVec3 *, prop_obj + 23) = joint_frame.position;
            prop_obj[57] |= ENEMY_TOWER_FLAG_DEAD_DONE;
        }
    }
    if (StageEvent_TestTrackBit(actor_obj, 0, 4)) {
        StageEvent_ClearTrackBit(actor_obj, 0, 4);
        EnemyTower_MotherSpawnAttack(actor_obj, 4);
    }
}
