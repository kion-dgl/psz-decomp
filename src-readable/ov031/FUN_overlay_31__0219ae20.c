// FUN_overlay_31__0219ae20 - readable. matched: src/ov031/FUN_overlay_31__0219ae20.c
/* Update Mother Core idle state: select next attack by phase and target distance. */
#define OV_SELF_0219AE20
#include "psz_ov031.h"

static inline int BossMother_IsCorePhase2(BossMotherCoreActor *core)
{
    return OV031_IS_PHASE2_BIT(core);
}

void BossMother_CoreIdleUpdate(BossMotherTimedState *state)
{
    BossMotherVec3 target_pos, core_pos;
    int range_sq;
    void *ai = state->ai_ctrl;
    BossMotherCoreActor *core = OV_PTR(BossMotherCoreActor *, state->actor);
    int dx, dy, dz, dz2, dx2, dy2, next_cmd, timer_done, unused_flag, in_range;

    timer_done = !(g_BossMother_ZeroFx < state->timer);
    if (OV031_BOOL_NEZ(timer_done)) {
        if (BossMother_IsCorePhase2(core) == 1) {
            target_pos = OV031_ZERO_VEC3_BY_ADDR();
            BossMother_CoreAiGetTargetPos(ai, &target_pos);
            core_pos = core->pos;

            dx = target_pos.x - core_pos.x;
            dy = target_pos.y - core_pos.y;
            dz = target_pos.z - core_pos.z;

            Fx32_MulToDst(&range_sq, &g_BossMother_CloseRangeDist, &g_BossMother_CloseRangeDist);

            dz2 = OV031_FX_SQ(dz);
            dx2 = OV031_FX_SQ(dx);
            dy2 = OV031_FX_SQ(dy);

            in_range = !(dz2 + (dx2 + dy2) >= range_sq);
            if (OV031_BOOL_NEZ(in_range))
                next_cmd = 8;
            else
                next_cmd = 6;
        } else
            next_cmd = 5;

        if (BossMother_CoreAiQueueCmd(ai, next_cmd) == 0)
            state->timer = 0x1f4000;
    }

    state->timer -= G8EnemyActor_GetSpeed(core);
}
