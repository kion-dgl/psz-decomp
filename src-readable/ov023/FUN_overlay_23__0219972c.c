// FUN_overlay_23__0219972c - readable. matched: src/ov023/FUN_overlay_23__0219972c.c
/* Hide the Booma model after death animation and flag completion. */
#define OV_SELF_0219972C
#include "psz_ov023.h"

void EnemyTower_BoomaDeathUpdate(int *state_obj)
{
    unsigned char *actor_obj = OV_PTR(unsigned char *, state_obj[1]);

    switch (state_obj[3]) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            ModelPartList_SetPartVisible(actor_obj, 0, 0);
            StageActor_LockFxBit(actor_obj, 1);
            state_obj[3] = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor_obj))
            OV_U32_AT(actor_obj, 148) |= ENEMY_TOWER_FLAG_DEAD_DONE;
        break;
    }
}
