// FUN_overlay_31__0219b250 - readable. matched: src/ov031/FUN_overlay_31__0219b250.c
/* Disable the Mother Core hit part corresponding to the given attack action ID. */
#define OV_SELF_0219B250
#include "psz_ov031.h"

void BossMother_CoreDisableActionPart(void *core, int action_id)
{
    switch (action_id) {
    case 8:
        G9EnemyPart_SetHitFlag(core, 1, 0);
        break;
    case 9:
        G9EnemyPart_SetHitFlag(core, 2, 0);
        break;
    case 7:
        G9EnemyPart_SetHitFlag(core, 3, 0);
        break;
    case 5:
        G9EnemyPart_SetHitFlag(core, 4, 0);
        break;
    case 6:
        G9EnemyPart_SetHitFlag(core, 5, 0);
        break;
    }
}
