// FUN_overlay_30__02199ddc - readable. matched: src/ov030/FUN_overlay_30__02199ddc.c
/* Re-select and network-broadcast Phobos's target when confusion toggles, target expires, or timer elapses. */
#define OV_SELF_02199DDC
#include "psz_ov030.h"

void EnemyShrine_PhobosAiSyncTarget(EnemyShrinePhobosAi *ai)
{
    EnemyShrinePhobosActor *actor = ai->actor;
    int cur_status = ActorSub_GetKind(actor->status_sub);
    int status_changed = 1;
    int entered_confuse = 0;
    int prev_status = ai->prev_status_kind;

    if (prev_status != ENEMY_SHRINE_STATUS_CONFUSED && cur_status == ENEMY_SHRINE_STATUS_CONFUSED)
        entered_confuse = 1;
    if (entered_confuse == 0) {
        if (prev_status != ENEMY_SHRINE_STATUS_CONFUSED || cur_status == ENEMY_SHRINE_STATUS_CONFUSED)
            status_changed = 0;
    }
    if (GameConfig_IsLocalPlayerContext(&g_EnemyShrine_GameConfigCtx)
        && ai->sync_pending == 0
        && (OV030_ENUM_BOOL(!ActorQuery_IsValidTargetId(ai->target_id))
            || OV030_ENUM_BOOL(ai->retarget_timer <= g_EnemyShrine_ZeroFx)
            || status_changed)) {
        int chosen_id;
        if (cur_status == ENEMY_SHRINE_STATUS_CONFUSED)
            chosen_id = FieldActor_FindNearestOther(actor->actor_id, &actor->pos);
        else
            chosen_id = EnemyAI_SelectBestTarget(actor);
        if (chosen_id != ENEMY_SHRINE_HANDLE_NONE) {
            ai->sync_pending = 1;
            EnemyShrine_PhobosSendTargetPacket(actor, chosen_id);
        }
    }
    ai->prev_status_kind = cur_status;
    ai->retarget_timer -= ENEMY_SHRINE_FX_ONE;
}
