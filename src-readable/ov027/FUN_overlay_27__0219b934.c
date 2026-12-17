// FUN_overlay_27__0219b934 - readable. matched: src/ov027/FUN_overlay_27__0219b934.c
/* Update the Tiger AI controller: choose lunge, strafe, prowl, or idle by target range. */
#define OV_SELF_0219B934
#include "psz_ov027.h"

void EnemyMakara_TigerAiUpdate(EnemyMakaraTigerAi *ai)
{
    EnemyMakaraVec3 delta;
    int dist_sq;
    if (EnemyMakara_TigerAiIsBusy(ai) == 1)
        return;
    if (StageActor_GetDeltaToTarget(ai->actor, ai->target_handle, &delta) == 1) {
        int dy = delta.y;
        int dx = delta.x;
        int dz = delta.z;
        long long z2 = OV_S64(dz) * dz;
        long long x2 = OV_S64(dx) * dx;
        long long y2 = OV_S64(dy) * dy;
        int rz = OV027_FX_ROUND_SHIFT(z2);
        int rx = OV027_FX_ROUND_SHIFT(x2);
        int ry = OV027_FX_ROUND_SHIFT(y2);
        dist_sq = rz + (rx + ry);
        if (EnemyMakara_TigerAiShouldLunge(ai, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai, ai->state_lunge);
            return;
        }
        if (EnemyMakara_TigerAiInStrafeRange(ai, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai, ai->state_strafe);
            return;
        }
        StageStateMachine_QueueNext(ai, ai->state_prowl);
    } else {
        void *idle_state;
        EnemyMakara_TigerAiFindTarget(ai);
        idle_state = ai->state_idle;
        if (OV027_ENUM_BOOL(idle_state == ai->current_state) == 0)
            StageStateMachine_QueueNext(ai, idle_state);
    }
}
