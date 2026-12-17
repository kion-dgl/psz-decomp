// FUN_overlay_24__0219a720 - readable. matched: src/ov024/FUN_overlay_24__0219a720.c
/* Acquire a Lizard target via confusion, shared pack aggro, or nearest party member in range. */
#define OV_SELF_0219A720
#include "psz_ov024.h"

void EnemyGurhacia_LizardAi_AcquireTarget(EnemyGurhaciaLizardAi *ai_ctrl)
{
    struct {
        int dist;
        EnemyGurhaciaVec3 delta;
        EnemyGurhaciaVec3 pos;
    } frame;
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor);
    int picked_id;
    void *shared_target;

    if (OV024_NONZERO(OV_U32(&actor->status_sub)) && ActorSub_GetKind(&actor->status_sub) == 3) {
        frame.pos = actor->pos;
        ai_ctrl->target_id = EnemyAI_FindNearestTarget(actor, &frame.pos);
        return;
    }
    if (g_EnemyGurhacia_LizardParams[1] != ENEMY_GURHACIA_HANDLE_NONE) {
        shared_target = ActorReg_GetPlayer(
            FieldActorMgr_FindSlot(g_EnemyGurhacia_FieldActorMgr, g_EnemyGurhacia_LizardParams[1])
        );
        if (shared_target && G8Actor_IsReadyForWarp(shared_target)) {
            ai_ctrl->target_id = g_EnemyGurhacia_LizardParams[1];
            actor->ext_extra = 1;
            return;
        }
    }
    g_EnemyGurhacia_LizardParams[1] = ENEMY_GURHACIA_HANDLE_NONE;
    picked_id = PartyMgr_FindNearestMember(&OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor)->pos);
    if (!actor->ext_extra) {
        if (!StageActor_GetDeltaToTarget(ai_ctrl->actor, picked_id, &frame.delta))
            return;
        G10_Vec3Length(&frame.dist, &frame.delta);
        if (OV024_ENUM_BOOL(frame.dist > g_EnemyGurhacia_LizardParams[2]))
            return;
    }
    ai_ctrl->target_id = picked_id;
}
