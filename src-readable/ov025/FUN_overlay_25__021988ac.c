// FUN_overlay_25__021988ac - readable. matched: src/ov025/FUN_overlay_25__021988ac.c
/* Handle Roc fatal hit: face the attacker if resolved, queue death state, and lock the state machine. */
#define OV_SELF_021988AC
#define OV025_ARM_ACOS
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_RocAiOnDeath(EnemyOzetteRocAi *ai_ctrl, const int *hit_packet)
{
    EnemyOzettePlayerActor *attacker = OV_PTR(EnemyOzettePlayerActor *,
        ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyOzette_EntityRegistry, hit_packet[0])));
    if (attacker) {
        const EnemyOzetteVec3Cpp *atk_pos = OV_PTR(const EnemyOzetteVec3Cpp *, &attacker->pos);
        EnemyOzetteVec3Cpp origin = OV_PTR_AT(EnemyOzetteVec3Cpp, ai_ctrl->actor, 0x38);
        EnemyOzetteVec3Cpp delta_vec(atk_pos->x - origin.x, atk_pos->y - origin.y, atk_pos->z - origin.z);
        unsigned short face_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta_vec).z_val());
        if (Vec3Fx_CopyNormalize(delta_vec).x_val() < 0)
            face_yaw = OV_U16(ENEMY_OZETTE_ANGLE_FULL - face_yaw);
        OV_PTR(EnemyOzetteRocActor *, ai_ctrl->actor)->yaw = face_yaw;
    }
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->lock_flags |= 1u;
}

#ifdef __cplusplus
}
#endif
