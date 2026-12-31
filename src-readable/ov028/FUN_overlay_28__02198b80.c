// FUN_overlay_28__02198b80 - readable. matched: src/ov028/FUN_overlay_28__02198b80.c
/* Handle Pobomma death by turning toward the killer and queuing the death state. */
#define OV_SELF_02198B80
#define OV028_ARM_MATH_PRAGMA
#define OV028_VEC_COPY_NORM_CPP
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_PobommaAiOnDeath(EnemyParuPobommaAi *ai, const int *killer_packet)
{
    EnemyParuPlayerActor *killer = OV_PTR(EnemyParuPlayerActor *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyParu_FieldActorMgr, killer_packet[0])));
    if (killer) {
        const EnemyParuVec3Cpp *killer_pos = OV_PTR(const EnemyParuVec3Cpp *, &killer->pos);
        EnemyParuVec3Cpp origin = *OV_PTR(EnemyParuVec3Cpp *, &OV_PTR(EnemyParuPobommaActor *, ai->actor)->pos);
        EnemyParuVec3Cpp delta(killer_pos->x - origin.x, killer_pos->y - origin.y, killer_pos->z - origin.z);
        unsigned short facing_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
        if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
            facing_yaw = OV_U16(ENEMY_PARU_ANGLE_FULL - facing_yaw);
        OV_PTR(EnemyParuPobommaActor *, ai->actor)->yaw = facing_yaw;
    }
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->ai_flags |= 1;
}

#ifdef __cplusplus
}
#endif
