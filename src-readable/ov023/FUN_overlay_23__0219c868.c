// FUN_overlay_23__0219c868 - readable. matched: src/ov023/FUN_overlay_23__0219c868.c
/* Advance Mother glide-combo swing track repetitions. */
#define OV_SELF_0219C868
#include "psz_ov023.h"

void EnemyTower_MotherGlideTickSwing(int *state_obj)
{
    void *actor_obj = OV_VPTR(state_obj[1]);

    switch (state_obj[12]) {
    case 1:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
            state_obj[12] = 2;
        }
        break;
    case 2:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            state_obj[10]--;
            if (state_obj[10] > 0)
                StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
            else {
                StageEvent_StartTrack(actor_obj, 0, 1, ENEMY_TOWER_FX_ONE, 15);
                state_obj[12] = 0;
            }
        }
        break;
    }
}
