// FUN_overlay_31__0219b318 - readable. matched: src/ov031/FUN_overlay_31__0219b318.c
/* Transition Mother Core to phase 2: swap meshes, install barrier, push players, spawn debris. */
#define OV_SELF_0219B318
#include "psz_ov031.h"

void BossMother_CoreEnterPhase2(BossMotherCoreActor *core)
{
    int col_shape[9];
    BossMotherVec3 player_pos, delta, clamped, scaled;
    int center[2];
    BossMotherFx distance, radius;
    int ratio, idx;
    void *col_mgr;
    unsigned char *player;

    if (OV031_IS_TRUE(core->phase_flags & 2))
        return;
    core->phase_flags |= 2;
    BossMother_CoreTriggerRage(core);
    core->pos = g_BossMother_CorePhase2Pos;
    G9EnemyPart_SetHitFlag(core, 0, 1);
    StageActor_SetStateFlagBit3(core);
    ModelPartList_SetPartVisible(core, 1, 0);
    ModelPartList_SetPartVisible(core, 2, 1);
    ModelPartList_SetPartVisible(core, 3, 0);
    center[0] = g_BossMother_CoreParams[10];
    center[1] = g_BossMother_CoreParams[12];
    ColCircle_Init(col_shape, center, BOSS_MOTHER_BARRIER_RADIUS);
    if (core->barrier_handle == BOSS_MOTHER_HANDLE_NONE) {
        col_mgr = G8ColMgr_GetInstance();
        if (col_mgr)
            core->barrier_handle = G8ColMgr_Register(col_mgr, col_shape);
    }
    for (idx = 0; idx <= 3; idx++) {
        player = OV_PTR(unsigned char *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossMother_FieldActorMgr, idx)));
        if (player && PlayerActor_IsActive(player)) {
            const BossMotherVec3 *ppos = OV_OFF_T(const BossMotherVec3, player, 0x9c);
            player_pos.x = ppos->x;
            player_pos.y = ppos->y;
            player_pos.z = ppos->z;
            G10_Vec3Sub(&delta, &player_pos, &g_BossMother_ArenaCenterPos);
            delta.y = g_BossMother_ZeroFx;
            distance.v = VecFx32_LengthV5(&delta);
            radius.v = BOSS_MOTHER_BARRIER_RADIUS;
            if (OV031_IS_TRUE(radius.v > distance.v)) {
                Fx32_DivPtr(&ratio, &radius, &distance);
                BossMother_Vec3ScaleFx(&scaled, &delta, &ratio);
                G10_Vec3Add(&clamped, &g_BossMother_ArenaCenterPos, &scaled);
                player_pos = clamped;
                PlayerActor_TeleportVec(player, &player_pos);
            }
        }
    }
    for (idx = 0; idx < 80; idx++)
        BossMother_CoreSpawnDebrisFx(core);
    BossMother_CoreAiScaleStagger(core->ai_ctrl, &g_BossMother_CorePhase2Stagger);
}
