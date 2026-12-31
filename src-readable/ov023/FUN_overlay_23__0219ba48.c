// FUN_overlay_23__0219ba48 - readable. matched: src/ov023/FUN_overlay_23__0219ba48.c
/* Update Mother target selection, timers, and stance transitions. */
#define OV_SELF_0219BA48
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherPatCtrlUpdate(EnemyTowerPatCtrlActor *pat_ctrl)
{
    EnemyTowerPatPredFn pred_cb;
    EnemyTowerPatStateFn exit_cb, enter_cb, update_cb;
    int dur_a, dur_b, dur_c;

    EnemyTower_MotherSelectTarget(pat_ctrl);
    if (pat_ctrl->active_slot && pat_ctrl->has_next()) {
        int do_commit = 1;
        if (EnemyTower_MotherHasPendingStance(pat_ctrl)) {
            do_commit = 0;
            pred_cb = 0;
            if (pat_ctrl->has_curr())
                pred_cb = g_EnemyTower_MotherPatPredTable[pat_ctrl->cur_stance];
            int can_switch = 1;
            if (pred_cb) {
                if ((pat_ctrl->*pred_cb)())
                    can_switch = 0;
            }
            if (can_switch) {
                if (pat_ctrl->cur_stance != -1) {
                    exit_cb = g_EnemyTower_MotherPatStateTable[pat_ctrl->cur_stance].exit;
                    (pat_ctrl->*exit_cb)();
                }
                enter_cb = g_EnemyTower_MotherPatStateTable[pat_ctrl->next_stance].enter;
                (pat_ctrl->*enter_cb)();
                do_commit = 1;
            }
        }
        if (do_commit) {
            pat_ctrl->target_id = pat_ctrl->next_target_id;
            pat_ctrl->cur_stance = pat_ctrl->next_stance;
            pat_ctrl->next_target_id = -1;
            pat_ctrl->next_stance = -1;
            pat_ctrl->sync_pending = 0;
            switch (pat_ctrl->cur_stance) {
            case 0:
                SaveUtil_RandInRange(&dur_a, &g_EnemyTower_MotherPatParam4, &g_EnemyTower_MotherPatParam3);
                pat_ctrl->stance_timer = dur_a;
                break;
            case 1:
                SaveUtil_RandInRange(&dur_b, &g_EnemyTower_MotherPatParam1, &g_EnemyTower_MotherPatParam5);
                pat_ctrl->stance_timer = dur_b;
                break;
            case 2:
                SaveUtil_RandInRange(&dur_c, &g_EnemyTower_MotherPatParam2, &g_EnemyTower_MotherPatParam0);
                pat_ctrl->stance_timer = dur_c;
                break;
            }
            PartyScore_Reset(OV023_PTR_ADD(pat_ctrl, 32));
        }
    }
    if (pat_ctrl->has_curr()) {
        update_cb = g_EnemyTower_MotherPatStateTable[pat_ctrl->cur_stance].update;
        (pat_ctrl->*update_cb)();
    }
}

#ifdef __cplusplus
}
#endif
