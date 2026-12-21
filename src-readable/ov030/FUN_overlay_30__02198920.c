// FUN_overlay_30__02198920 - readable. matched: src/ov030/FUN_overlay_30__02198920.c
/* Handle Eulid death event: face the killer, queue death state, and lock transitions. */
#define OV_SELF_02198920
#define OV030_ARM_MATH_PRAGMA
#define OV030_VEC3_NORMALIZE_RETVAL
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyShrine_EulidAiOnDeath(EnemyShrineSimpleAiCpp *ai, const int *killer_packet)
{
    EnemyShrinePlayerCpp *killer = OV_PTR(EnemyShrinePlayerCpp *,
        ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyShrine_FieldActorMgr, killer_packet[0])));
    if (killer) {
        const EnemyShrineVec3Cpp *killer_pos = &killer->pos;
        EnemyShrineVec3Cpp origin = ai->actor->pos;
        EnemyShrineVec3Cpp delta_vec(killer_pos->x - origin.x, killer_pos->y - origin.y, killer_pos->z - origin.z);
        unsigned short face_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(delta_vec).z_val());
        if (Vec3Fx_CopyNormalize(delta_vec).x_val() < 0)
            face_yaw = OV_U16(ENEMY_SHRINE_ANGLE_FULL - face_yaw);
        ai->actor->yaw = face_yaw;
    }
    StageStateMachine_QueueNext(ai, ai->death_state);
    ai->state_flags |= 1u;
}

#ifdef __cplusplus
}
#endif
