// FUN_overlay_24__02198310 - readable. matched: src/ov024/FUN_overlay_24__02198310.c
/* Face the lethal attacker if valid, queue the Snake death state, and lock the state machine. */
#define OV_SELF_02198310
#define OV024_ARM_ACOS
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_SnakeAi_OnDeathPacket(EnemyGurhaciaSnakeAi *ai_ctrl, const int *packet)
{
    EnemyGurhaciaPlayerActor *target = OV_PTR(
        EnemyGurhaciaPlayerActor *,
        ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyGurhacia_FieldActorMgr, packet[0]))
    );
    if (target) {
        const EnemyGurhaciaCppVec *target_pos = OV_PTR(const EnemyGurhaciaCppVec *, &target->pos);
        EnemyGurhaciaCppVec origin = *OV_PTR(
            EnemyGurhaciaCppVec *,
            &OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor)->pos
        );
        EnemyGurhaciaCppVec delta(target_pos->x - origin.x, target_pos->y - origin.y, target_pos->z - origin.z);
        unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
        if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
            heading = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - heading);
        OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor)->yaw = heading;
    }
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->host_flags |= 1u;
}

#ifdef __cplusplus
}
#endif
