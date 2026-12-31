// FUN_overlay_31__0219b87c - readable. matched: src/ov031/FUN_overlay_31__0219b87c.c
/* Spawn a target reticle on a player joint and launch a falling meteor above the arena. */
#define OV031_CPP_METEOR_FX
#define OV031_CPP_FX_RETVAL
#define OV_SELF_0219B87C
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_CoreLaunchPlayerMeteor(BossMotherCoreActor *core, int *player_slot)
{
    BossMotherMtx43 joint_mtx;
    BossMotherMtx33 joint_rot;
    BossMotherVec3 joint_pos, drop_pos, velocity;
    int owner_id, unused_fx, slot;
    char *member = OV_PTR(char *, BattleParty_GetMember(*player_slot));
    void *model, *fx_obj;
    int delay, sin_idx;

    if (!member || !(model = OV_VPTR_AT(member, 0x8c)))
        return;
    delay = StageActor_RandRange(core, 20);
    slot = HandleTable_FindFreeSlot(core);
    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        G10_ModelGetJointTransform(model, 0, &joint_mtx, &joint_rot);
        vec3_set(&joint_pos, joint_mtx.m[9], joint_mtx.m[10], joint_mtx.m[11]);
        fx_obj = psz_new(272);
        if (fx_obj) {
            owner_id = core->actor_id;
            fx_obj = BossMother_ReticleFxCtor(fx_obj, core, &joint_pos, &owner_id, player_slot, delay);
        }
        HandleTable_BindSlot(core, fx_obj, slot, 0);
    }
    sin_idx = OV_U16(StageActor_RandRange(core, 0x6000) + BOSS_MOTHER_METEOR_YAW_BASE);
    sin_idx >>= 4;
    drop_pos.x = g_BossMother_SinCosTable[sin_idx * 2];
    drop_pos.y = 0;
    drop_pos.z = g_BossMother_SinCosTable[sin_idx * 2 + 1];
    CurveSpline_ScaleVec3InPlace(&drop_pos, &g_BossMother_MeteorSpreadRadius);
    {
        BossMotherVec3 *core_pos = &core->pos;
        drop_pos.x += core_pos->x;
        drop_pos.y += core_pos->y;
        drop_pos.z += core_pos->z;
    }
    drop_pos.y -= Fx32_MulToDst(g_BossMother_MeteorDropSpeed, OV031_INT_TO_FX_F(delay)).val();
    velocity.x = 0;
    velocity.y = g_BossMother_CoreParams[5];
    velocity.z = 0;
    BossMother_CoreSpawnMeteorFx(core, &drop_pos, &velocity, 50);
}
#ifdef __cplusplus
}
#endif
