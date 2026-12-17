// FUN_overlay_26__02198264 - readable. matched: src/ov026/FUN_overlay_26__02198264.c
/* Handle Usanny death: face the attacking player if found, queue death state, and lock AI. */
#define OV_SELF_02198264
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyRioh_UsannyAiOnDeath(EnemyRiohUsannyAi *ai_ctrl, const int *packet)
{
    EnemyRiohPlayerCpp *target = OV_PTR(EnemyRiohPlayerCpp *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyRioh_EntityRegistry, packet[0])));
    if (target) {
        EnemyRiohActorCpp *actor = OV_PTR(EnemyRiohActorCpp *, ai_ctrl->actor);
        const EnemyRiohVec3Cpp *target_pos = &target->pos;
        EnemyRiohVec3Cpp origin = actor->pos;
        EnemyRiohVec3Cpp delta(target_pos->x - origin.x, target_pos->y - origin.y, target_pos->z - origin.z);
        unsigned short angle = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
        if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
            angle = OV_U16(ENEMY_RIOH_ANGLE_FULL - angle);
        OV_PTR(EnemyRiohActorCpp *, ai_ctrl->actor)->yaw = angle;
    }
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1;
}

#ifdef __cplusplus
}
#endif
