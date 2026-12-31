// FUN_overlay_27__0219a0b8 - readable. matched: src/ov027/FUN_overlay_27__0219a0b8.c
/* Handle Mole hit events: counterattack with claw/rock when guarding, or flinch. */
#define OV_SELF_0219A0B8
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_MoleAiOnHit(EnemyMakaraMoleAi *ai, unsigned int unused_hit, int *hit_packet, int stagger_count)
{
    if (OV_BOOL_TEST(ai->state_guard == ai->current_state)) {
        EnemyMakaraPlayerActor *attacker;
        ai->target_handle = hit_packet[0];
        attacker = OV_PTR(EnemyMakaraPlayerActor *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_EnemyMakara_FieldActorMgr, hit_packet[0])));
        if (attacker) {
            EnemyMakaraActorCpp *actor = OV_PTR(EnemyMakaraActorCpp *, ai->actor);
            const EnemyMakaraVec3Cpp *attacker_pos = OV_PTR(const EnemyMakaraVec3Cpp *, &attacker->pos);
            EnemyMakaraVec3Cpp origin = actor->pos;
            EnemyMakaraVec3Cpp delta(attacker_pos->x - origin.x, attacker_pos->y - origin.y, attacker_pos->z - origin.z);
            unsigned short heading_diff = EnemyMakara_MoleCalcHeadingDiff(actor, &delta);
            if (heading_diff <= ENEMY_MAKARA_ANGLE_QUARTER && OV_BOOL_TEST(VecFx32_LengthV5(&delta) < g_EnemyMakara_MoleCounterRanges[0])) {
                ai->ai_flags |= 1;
                StageStateMachine_QueueNext(ai, ai->state_claw);
            } else if (heading_diff <= ENEMY_MAKARA_ANGLE_QUARTER && OV_BOOL_TEST(VecFx32_LengthV5(&delta) < g_EnemyMakara_MoleCounterRanges[1])) {
                ai->ai_flags |= 1;
                StageStateMachine_QueueNext(ai, ai->state_rock);
            } else
                StageStateMachine_QueueNext(ai, ai->state_flinch);
            ai->ai_flags &= ~2u;
        }
    } else if (stagger_count != ENEMY_MAKARA_HANDLE_NONE) {
        unsigned int flags = ai->ai_flags;
        if (!OV_BOOL_TEST(flags & 1) && !OV_BOOL_TEST(flags & 4)) {
            if (stagger_count >= 1)
                ai->ai_flags |= 2;
            StageStateMachine_QueueNext(ai, ai->state_flinch);
        }
    }
}

#ifdef __cplusplus
}
#endif
