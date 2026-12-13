// FUN_overlay_29__021990a8 - readable. matched: src/ov029/FUN_overlay_29__021990a8.c
/* Turn Finjer toward its killer on fatal hit and enter the death AI state. */
#define OV_SELF_021990A8
#define OV029_VEC3_NORMALIZE_RETVAL
#define OV029_ARM_ACOS_PRAGMA
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_FinjerAiOnDeath(EnemyArcaFinjerAi *ai, const int *hit_packet)
{
    EnemyArcaPlayerActor *killer = OV_PTR(EnemyArcaPlayerActor *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyArca_FieldActorMgr, hit_packet[0])));
    if (killer) {
        const EnemyArcaVec3Cpp *killer_pos = OV_PTR(const EnemyArcaVec3Cpp *, &killer->pos);
        EnemyArcaVec3Cpp origin = *OV_PTR(const EnemyArcaVec3Cpp *, &OV_PTR(EnemyArcaFinjerActor *, ai->actor)->pos);
        EnemyArcaVec3Cpp delta(killer_pos->x - origin.x, killer_pos->y - origin.y, killer_pos->z - origin.z);
        unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(delta).z_val());
        if (Vec3Fx_CopyNormalize(delta).x_val() < 0)
            heading = OV_U16(ENEMY_ARCA_ANGLE_FULL - heading);
        OV_PTR(EnemyArcaFinjerActor *, ai->actor)->yaw = heading;
    }
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1u;
}

#ifdef __cplusplus
}
#endif
