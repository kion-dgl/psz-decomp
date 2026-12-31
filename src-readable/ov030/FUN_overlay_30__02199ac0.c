// FUN_overlay_30__02199ac0 - readable. matched: src/ov030/FUN_overlay_30__02199ac0.c
/* Test Phobos blade-throw, forward-slash, and close-bash attack cones and queue ready attacks. */
#define OV_SELF_02199AC0
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyShrine_PhobosAiTryAttack(EnemyShrinePhobosAiPodCpp *ai)
{
    EnemyShrineActorPodCpp *actor = ai->actor;
    unsigned short actor_yaw = actor->yaw;
    EnemyShrineVec3PodCpp *actor_pos = &actor->pos;
    EnemyShrineConeQueryCpp cone;
    EnemyShrineVec3PodCpp back_offset, shifted_origin;
    int sc_idx;

    if (OV_BOOL_TEST(ai->throw_cooldown <= g_EnemyShrine_ZeroFx)) {
        EnemyShrine_PhobosConeQueryInit(&cone);
        cone.origin = *actor_pos;
        cone.yaw = actor_yaw;
        cone.half_angle = 0x11c7;
        cone.flags |= 4u;
        EnemyShrine_PhobosConeQuerySetMinDist(&cone, 0x7000);
        EnemyShrine_PhobosConeQuerySetMaxDist(&cone, 0x19000);
        cone.target_id = ai->target_id;
        if (TargetQuery_TestRangeCone(&cone) && EnemyShrine_PhobosIsBladeHeld(actor)) {
            StageStateMachine_QueueNext(ai, ai->throw_state);
            ai->throw_cooldown = g_EnemyShrine_PhobosAiParams[8];
            return 1;
        }
    }
    if (OV_BOOL_TEST(ai->slash_cooldown <= g_EnemyShrine_ZeroFx)) {
        EnemyShrine_PhobosConeQueryInit(&cone);
        cone.origin = *actor_pos;
        cone.yaw = actor_yaw;
        cone.half_angle = 0xf1c;
        cone.flags |= 4u;
        EnemyShrine_PhobosConeQuerySetMinDist(&cone, 0x4000);
        EnemyShrine_PhobosConeQuerySetMaxDist(&cone, 0x8000);
        cone.target_id = ai->target_id;
        if (TargetQuery_TestRangeCone(&cone)) {
            ai->in_melee_cone = 1;
            if (EnemyShrine_PhobosIsBladeHeld(actor) && OV_BOOL_TEST(ai->melee_hold_timer <= g_EnemyShrine_ZeroFx)) {
                StageStateMachine_QueueNext(ai, ai->slash_state);
                ai->slash_cooldown = g_EnemyShrine_PhobosAiParams[10];
                return 1;
            }
        }
    }
    if (OV_BOOL_TEST(ai->bash_cooldown <= g_EnemyShrine_ZeroFx)) {
        sc_idx = (actor_yaw >> 4) * 2;
        back_offset.x = g_EnemyShrine_SinCosTable[sc_idx];
        back_offset.y = 0;
        back_offset.z = g_EnemyShrine_SinCosTable[sc_idx + 1];
        back_offset.x = OV030_FX_MUL_I(back_offset.x, 0x4000);
        back_offset.y = OV030_FX_MUL_I(back_offset.y, 0x4000);
        back_offset.z = OV030_FX_MUL_I(back_offset.z, 0x4000);
        EnemyShrine_PhobosConeQueryInit(&cone);
        G10_Vec3Sub(&shifted_origin, actor_pos, &back_offset);
        cone.origin = shifted_origin;
        cone.yaw = actor_yaw;
        cone.half_angle = 0x1000;
        cone.flags |= 4u;
        EnemyShrine_PhobosConeQuerySetMinDist(&cone, 0x4000);
        EnemyShrine_PhobosConeQuerySetMaxDist(&cone, 0x7000);
        cone.target_id = ai->target_id;
        if (TargetQuery_TestRangeCone(&cone)) {
            ai->in_melee_cone = 1;
            if (OV_BOOL_TEST(ai->melee_hold_timer <= g_EnemyShrine_ZeroFx)) {
                StageStateMachine_QueueNext(ai, ai->bash_state);
                ai->bash_cooldown = g_EnemyShrine_PhobosAiParams[9];
                return 1;
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
