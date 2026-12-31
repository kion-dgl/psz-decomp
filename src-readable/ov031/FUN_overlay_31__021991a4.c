// FUN_overlay_31__021991a4 - readable. matched: src/ov031/FUN_overlay_31__021991a4.c
/* Update Blade jump state: parabolic arc across the 5x5 grid with hit toggle and landing. */
#define OV031_CPP_JUMP_FX
#define OV031_CPP_FX_RETVAL
#define OV_SELF_021991A4
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_BladeJumpUpdate(void *state_ptr)
{
    BossMotherJumpState *state = OV_PTR(BossMotherJumpState *, state_ptr);
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    void *ai = state->ai_ctrl;
    int channel = blade->anim_channel;

    switch (state->step) {
    case 0: {
        int delta = G8EnemyActor_GetSpeed(blade);
        state->elapsed += delta;
        if (OV_BOOL_TEST(state->elapsed > g_BossMother_JumpParamsRaw[4])) {
            state->elapsed = 0;
            BossMother_BladeMoveGridCell(blade, &state->target_cell);
            BossMother_BladePlayJumpSfx(blade);
            state->step = 1;
        }
        break;
    }
    case 1: {
        BossMotherVec3Cpp position;
        BossMotherFxCpp quadratic = Fx32_DivPtr(
            &(-Fx32_MulToDst(&BossMotherFxCpp(0x4000), &g_BossMother_JumpPeakHeight)),
            &Fx32_MulToDst(&g_BossMother_JumpDuration, &g_BossMother_JumpDuration));
        BossMotherFxCpp linear = Fx32_DivPtr(
            &Fx32_MulToDst(&BossMotherFxCpp(0x4000), &g_BossMother_JumpPeakHeight),
            &g_BossMother_JumpDuration);

        position.v[0] = state->end_pos.x - state->start_pos.x;
        position.v[1] = state->end_pos.y - state->start_pos.y;
        position.v[2] = state->end_pos.z - state->start_pos.z;

        int t_ratio = Fx32_DivPtr(&OV_PTR_AT(BossMotherFxCpp, state, 0x2c), &g_BossMother_JumpDuration).v;
        position.v[0] = BossMother_FxMulInline(position.v[0], t_ratio);
        position.v[1] = BossMother_FxMulInline(position.v[1], t_ratio);
        position.v[2] = BossMother_FxMulInline(position.v[2], t_ratio);
        position.v[0] += state->start_pos.x;
        position.v[1] += state->start_pos.y;
        position.v[2] += state->start_pos.z;

        position.v[1] += BossMother_AddFxInline(
            Fx32_MulToDst(&Fx32_MulToDst(&quadratic, &OV_PTR_AT(BossMotherFxCpp, state, 0x2c)), &OV_PTR_AT(BossMotherFxCpp, state, 0x2c)),
            Fx32_MulToDst(&linear, &OV_PTR_AT(BossMotherFxCpp, state, 0x2c)));
        OV_PTR_AT(BossMotherVec3Cpp, blade, 0x38) = position;

        int hit_group = blade->hit_group;
        if (OV_BOOL_TEST(g_BossMother_JumpParamsRaw[2] < position.v[1]))
            G9EnemyPart_SetHitFlag(blade, hit_group, 0);
        else
            G9EnemyPart_SetHitFlag(blade, hit_group, 1);

        int delta = G8EnemyActor_GetSpeed(blade);
        state->elapsed += delta;
        if (OV_BOOL_TEST(state->elapsed > g_BossMother_JumpParamsRaw[1])) {
            OV_PTR_AT(BossMotherVec3Cpp, blade, 0x38) = OV_PTR_AT(BossMotherVec3Cpp, state, 0x20);
            BossMother_BladePlayLandSfx(blade);
            state->step = 2;
        } else if (StageEvent_IsTrackEmpty(blade, channel) && OV_BOOL_TEST(state->elapsed > g_BossMother_JumpParamsRaw[3]))
            StageEvent_StartTrack(blade, channel, 2, BOSS_MOTHER_FX_ONE, 0);
        break;
    }
    case 2:
        if (StageEvent_IsTrackEmpty(blade, channel) && !BossMother_BladeAiQueueCmd(ai, 3))
            StageEvent_StartTrack(blade, channel, 0, BOSS_MOTHER_FX_ONE, 0);
        break;
    case 3:
        if (!BossMother_BladeAiQueueCmd(ai, 3))
            StageEvent_StartTrack(blade, channel, 0, BOSS_MOTHER_FX_ONE, 0);
        state->step = 2;
        break;
    }
}
#ifdef __cplusplus
}
#endif
