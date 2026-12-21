// FUN_overlay_23__0219bc60 - readable. matched: src/ov023/FUN_overlay_23__0219bc60.c
/* Acquire or refresh the Mother target player and broadcast sync. */
#define OV_SELF_0219BC60
#include "psz_ov023.h"

void EnemyTower_MotherSelectTarget(int *ai_host)
{
    int *actor_obj = OV_PTR(int *, ai_host[1]);
    int cur_kind = ActorSub_GetKind(actor_obj + 25);
    int did_change = 1;
    int entered_alt = 0;
    int prev_kind = ai_host[29];

    if (prev_kind != 3 && cur_kind == 3)
        entered_alt = 1;
    if (entered_alt == 0) {
        if (!(prev_kind == 3 && cur_kind != 3))
            did_change = 0;
    }
    if (GameConfig_IsLocalPlayerContext(g_EnemyTower_GameConfig)
        && ai_host[31] == 0
        && (OV023_ENUM_BOOL(!ActorQuery_IsValidTargetId(ai_host[25]))
            || OV023_ENUM_BOOL(ai_host[30] <= g_EnemyTower_ZeroFx)
            || did_change)) {
        int picked_id;
        if (cur_kind == 3)
            picked_id = FieldActor_FindNearestOther(actor_obj[3], actor_obj + 14);
        else
            picked_id = EnemyAI_SelectBestTarget(actor_obj);
        if (picked_id != -1) {
            int stance_id = EnemyTower_MotherResolveStance(ai_host);
            EnemyTower_MotherSendTargetPkt(actor_obj, picked_id, stance_id);
            ai_host[31] = 1;
        }
    }
    ai_host[30] -= G8EnemyActor_GetSpeed(actor_obj);
}
