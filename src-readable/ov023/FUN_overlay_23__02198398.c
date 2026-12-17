// FUN_overlay_23__02198398 - readable. matched: src/ov023/FUN_overlay_23__02198398.c
/* Acquire or refresh the nearest valid player target for Rappy AI. */
#define OV_SELF_02198398
#include "psz_ov023.h"

enum { E0 = 0, E1 = 1 };

void EnemyTower_RappyAiSelectTarget(int *self) {
    int *owner_actor = OV_PTR(int *, self[1]);
    int cur_yaw = ActorSub_GetKind(owner_actor + 25);
    int ov_changed = 1;
    int entry_arr = 0;
    int ov_old = self[14];
    if (ov_old != 3 && cur_yaw == 3) entry_arr = 1;
    if (entry_arr == 0) {
        if (ov_old == 3 && cur_yaw != 3) ; else ov_changed = 0;
    }
    if (GameConfig_IsLocalPlayerContext(&g_EnemyTower_GameConfig) && self[16] == 0 && ((!ActorQuery_IsValidTargetId(self[13]) ? E1 : E0) || ((self[12] <= g_EnemyTower_ZeroFx) ? E1 : E0) || ov_changed)) {
        int selected;
        if (cur_yaw == 3) selected = FieldActor_FindNearestOther(owner_actor[3], owner_actor + 14);
        else selected = EnemyAI_SelectBestTarget(owner_actor);
        if (selected != -1) {
            self[16] = 1;
            EnemyTower_RappySendTargetPkt(owner_actor, selected);
        }
    }
    self[14] = cur_yaw;
    self[12] -= 4096;
}
