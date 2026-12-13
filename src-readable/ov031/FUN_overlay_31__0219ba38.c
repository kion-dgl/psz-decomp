// FUN_overlay_31__0219ba38 - readable. matched: src/ov031/FUN_overlay_31__0219ba38.c
/* Spawn a randomized shatter debris particle around Mother Core during phase-2 entry. */
#define OV_SELF_0219BA38
#include "psz_ov031.h"

void BossMother_CoreSpawnDebrisFx(BossMotherCoreActor *core)
{
    BossMotherDebrisSpawnFrame frame;
    int slot = HandleTable_FindFreeSlot(core);

    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        int sin_idx = OV031_SINCOS_IDX_MUL(StageActor_RandRange(core, 0x6000) - 0x3000);
        void *fx_obj;

        vec3_set(&frame.vel_x, g_BossMother_SinCosTable[sin_idx], StageActor_RandRange(core, 0x14cd) + BOSS_MOTHER_DEBRIS_MIN_VEL, g_BossMother_SinCosTable[sin_idx + 1]);
        frame.speed_scale = StageActor_RandRange(core, 0x1800) + BOSS_MOTHER_DEBRIS_MIN_VEL;
        CurveSpline_ScaleVec3InPlace(&frame.vel_x, &frame.speed_scale);
        fx_obj = psz_new(272);
        if (fx_obj) {
            frame.owner_id = core->actor_id;
            fx_obj = BossMother_DebrisFxCtor(fx_obj, &core->pos, &frame.vel_x, &frame.owner_id);
        }
        HandleTable_BindSlot(core, fx_obj, slot, 0);
    }
}
