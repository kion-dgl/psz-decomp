// FUN_overlay_23__0219cc70 - readable. matched: src/ov023/FUN_overlay_23__0219cc70.c
/* Step the Mother triple-slash phases and return to default on end. */
#define OV_SELF_0219CC70
#include "psz_ov023.h"

void EnemyTower_MotherSlashUpdate(int *state_obj)
{
    void *actor_obj = OV_VPTR(state_obj[1]);
    void *host_obj = OV_VPTR(state_obj[2]);

    switch (state_obj[3]) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
            state_obj[3] = 1;
        }
        break;
    case 1:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            state_obj[4]--;
            if (state_obj[4] > 0)
                StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
            else {
                StageEvent_StartTrack(actor_obj, 0, 8, ENEMY_TOWER_FX_ONE, 0);
                state_obj[3] = 2;
            }
        }
        break;
    case 2:
        if (StageEvent_IsTrackEmpty(actor_obj, 0))
            StageStateMachine_QueueDefault(host_obj);
        break;
    }
}
