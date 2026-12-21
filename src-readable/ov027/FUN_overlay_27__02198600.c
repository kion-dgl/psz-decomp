// FUN_overlay_27__02198600 - readable. matched: src/ov027/FUN_overlay_27__02198600.c
/* Refresh the Armadillo AI target selection and broadcast target-sync packets when needed. */
#define OV_SELF_02198600
#include "psz_ov027.h"

void EnemyMakara_ArmadilloAiRefreshTarget(EnemyMakaraArmadilloAi *ai)
{
    EnemyMakaraActorBase *actor = OV_PTR(EnemyMakaraActorBase *, ai->actor);
    int sub_kind = ActorSub_GetKind(actor->sub_state);
    int mode_changed = 1;
    int entered_confuse = 0;
    int prev_kind = ai->prev_sub_kind;
    if (prev_kind != 3 && sub_kind == 3)
        entered_confuse = 1;
    if (entered_confuse == 0) {
        if (prev_kind != 3 || sub_kind == 3)
            mode_changed = 0;
    }
    if (GameConfig_IsLocalPlayerContext(&g_EnemyMakara_GameConfig) && ai->target_sync_pending == 0 &&
        (OV027_ENUM_BOOL(!ActorQuery_IsValidTargetId(ai->target_handle)) ||
         OV027_ENUM_BOOL(ai->target_timer <= g_EnemyMakara_ZeroFx) || mode_changed)) {
        int chosen_target;
        if (sub_kind == 3)
            chosen_target = FieldActor_FindNearestOther(actor->actor_id, &actor->pos);
        else
            chosen_target = EnemyAI_SelectBestTarget(actor);
        if (chosen_target != ENEMY_MAKARA_HANDLE_NONE) {
            ai->target_sync_pending = 1;
            EnemyMakara_ArmadilloSendTargetPacket(actor, chosen_target);
        }
    }
    ai->prev_sub_kind = sub_kind;
    ai->target_timer -= ENEMY_MAKARA_FX_ONE;
}
