// FUN_overlay_27__0219a500 - readable. matched: src/ov027/FUN_overlay_27__0219a500.c
/* Update the Mole claw-slash attack: track target early and lunge during active windows. */
#define OV_SELF_0219A500
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

void EnemyMakara_MoleClawUpdate(EnemyMakaraTimedState *state)
{
    EnemyMakaraActorBase *actor = OV_PTR(EnemyMakaraActorBase *, state->actor);
    void *ai = state->ai_ctrl;
    EnemyMakaraVec3 target, dir, scaled, unit, next_pos;
    int elapsed, trig_idx, lunge_step;
    long long sx, sy, sz;
    if (state->phase < 0x14000 && EnemyMakara_MoleAiGetTargetPos(ai, &target))
        EnemyMakara_MoleTurnTowardTarget(actor, &target);
    elapsed = state->phase;
    if ((elapsed >= 0x14000 && elapsed < 0x19000) || (elapsed >= 0x23000 && elapsed < 0x28000)) {
        trig_idx = OV027_SINCOS_IDX(actor->yaw);
        dir.x = g_EnemyMakara_SinCosTable[trig_idx];
        dir.y = 0;
        dir.z = g_EnemyMakara_SinCosTable[trig_idx + 1];
        lunge_step = OV027_FX_MUL_I(G8EnemyActor_GetSpeed(actor), 0x333);
        unit = dir;
        if (unit.x || unit.y || unit.z)
            StageVec3_NormalizeHw(&unit, &unit);
        sx = OV_S64(unit.x) * lunge_step;
        sy = OV_S64(unit.y) * lunge_step;
        sz = OV_S64(unit.z) * lunge_step;
        vec3_set(&scaled, OV027_FX_ROUND_SHIFT_H(sx), OV027_FX_ROUND_SHIFT_H(sy), OV027_FX_ROUND_SHIFT_H(sz));
        dir = scaled;
        {
            EnemyMakaraVec3 *cur_pos = &actor->pos;
            vec3_set(&next_pos, cur_pos->x + dir.x, cur_pos->y + dir.y, cur_pos->z + dir.z);
        }
        G8EnemyActor_SetPos(actor, &next_pos);
    }
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    elapsed = G8EnemyActor_GetSpeed(actor);
    state->phase += elapsed;
}
