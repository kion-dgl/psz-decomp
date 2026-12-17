// FUN_overlay_24__02199810 - readable. matched: src/ov024/FUN_overlay_24__02199810.c
/* Refresh and network-sync the Lion AI's target whenever invalid, expired, or confused. */
#define OV_SELF_02199810
#include "psz_ov024.h"

void EnemyGurhacia_LionAi_UpdateTarget(EnemyGurhaciaLionAi *ai_ctrl)
{
    EnemyGurhaciaLionActor *actor = OV_PTR(EnemyGurhaciaLionActor *, ai_ctrl->actor);
    int cur_status = ActorSub_GetKind(&actor->status_sub);
    int status_changed = 1;
    int entered_confuse = 0;
    int prev_status = ai_ctrl->prev_status;

    if (prev_status != 3 && cur_status == 3)
        entered_confuse = 1;
    if (entered_confuse == 0) {
        if (prev_status != 3 || cur_status == 3)
            status_changed = 0;
    }
    if (GameConfig_IsLocalPlayerContext(&g_EnemyGurhacia_GameConfig) &&
        ai_ctrl->sync_pending == 0 &&
        (OV024_ENUM_BOOL(!ActorQuery_IsValidTargetId(ai_ctrl->target_id)) ||
         OV024_ENUM_BOOL(ai_ctrl->retarget_timer <= g_EnemyGurhacia_ZeroFx) ||
         status_changed)) {
        int picked_id;
        if (cur_status == 3)
            picked_id = FieldActor_FindNearestOther(actor->actor_id, &actor->pos);
        else
            picked_id = EnemyAI_SelectBestTarget(actor);
        if (picked_id != ENEMY_GURHACIA_HANDLE_NONE) {
            ai_ctrl->sync_pending = 1;
            EnemyGurhacia_LionActor_SendTargetSync(actor, picked_id);
        }
    }
    ai_ctrl->prev_status = cur_status;
    ai_ctrl->retarget_timer -= ENEMY_GURHACIA_FX_ONE;
}
