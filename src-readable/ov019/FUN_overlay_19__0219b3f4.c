// FUN_overlay_19__0219b3f4 - readable. matched: src/ov019/FUN_overlay_19__0219b3f4.c
/* Evaluate Dark Falz's ground and airborne attack priority chains, pick primary/alternate targets, and broadcast the chosen command. */
#define OV_SELF_0219B3F4
#include "psz_ov019.h"

void BossDarkFalz_AiSelectNextAction(void *ai_ctrl)
{
    void *actor = OV_VPTR_AT(ai_ctrl, 4);
    BossDarkFalzTargetQuery query;
    int local_slot, farthest_slot, nearest_slot;

    if (OV_S8_AT(ai_ctrl, 0x70))
        return;
    ++OV_S32_AT(ai_ctrl, 0x98);
    Mem_FillZeroBytes(&query.command, 0, 12);
    query.command.primary_target = -1;
    query.command.alternate_target = -1;
    query.command.kind = 15;
    query.position = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
    local_slot = G8NetMode_GetLocalSlot(g_BossDarkFalz_GameConfig);
    farthest_slot = PartyMgr_FindFarthestMember(&query);
    nearest_slot = PartyMgr_FindNearestMember(&query);
    query.command.primary_target = local_slot;
    query.command.alternate_target = local_slot != nearest_slot ? nearest_slot : local_slot != farthest_slot ? farthest_slot : -1;
    if (OV_S32_AT(ai_ctrl, 0x90) == 1) {
        if (BossDarkFalz_AiShouldDescend(ai_ctrl) == 1)
            query.command.kind = 12;
        else if (BossDarkFalz_AiShouldCastOrbMeteor(ai_ctrl) == 1)
            query.command.kind = 6;
        else if (BossDarkFalz_AiShouldFireMegaBeam(ai_ctrl) == 1)
            query.command.kind = 4;
        else {
            query.command.kind = 13;
            query.command.variant = StageActor_RandRange(actor, 5);
        }
    } else {
        if (BossDarkFalz_AiShouldCastOrbMeteor(ai_ctrl) == 1)
            query.command.kind = 6;
        else if (BossDarkFalz_AiShouldAscend(ai_ctrl) == 1)
            query.command.kind = 11;
        else if (BossDarkFalz_AiShouldCastPillar(ai_ctrl) == 1) {
            query.command.kind = 7;
            query.command.primary_target = nearest_slot;
            query.command.alternate_target = farthest_slot;
        } else if (BossDarkFalz_AiShouldUseCrystals(ai_ctrl) == 1)
            query.command.kind = BossDarkFalz_HasActiveCrystal(actor) == 1 ? 9 : 8;
        else if (BossDarkFalz_AiShouldIdleTaunt(ai_ctrl) == 1) {
            query.command.variant = StageActor_RandRange(actor, G8NetMode_CanRecruitNpc(g_BossDarkFalz_GameConfig) == 1 ? 2 : 3);
            query.command.kind = 15;
        } else if (BossDarkFalz_AiShouldFireMegaBeam(ai_ctrl) == 1)
            query.command.kind = 4;
        else {
            query.command.kind = 14;
            query.command.primary_target = farthest_slot;
        }
    }
    if (nearest_slot == -1 && farthest_slot == -1)
        query.command.kind = 16;
    BossDarkFalz_BroadcastActionCmd(OV_VPTR_AT(ai_ctrl, 4), &query.command);
    OV_S32_AT(ai_ctrl, 0x8c) = 0;
}
