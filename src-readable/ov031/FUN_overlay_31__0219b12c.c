// FUN_overlay_31__0219b12c - readable. matched: src/ov031/FUN_overlay_31__0219b12c.c
/* Enable the Mother Core hit part corresponding to the given attack action ID. */
#define OV_SELF_0219B12C
#include "psz_ov031.h"

void BossMother_CoreEnableActionPart(void *core, int action_id)
{
    switch (action_id) {
    case 8:
        G9EnemyPart_SetHitFlag(core, 1, 1);
        break;
    case 9:
        G9EnemyPart_SetHitFlag(core, 2, 1);
        break;
    case 7:
        G9EnemyPart_SetHitFlag(core, 3, 1);
        break;
    case 5:
        G9EnemyPart_SetHitFlag(core, 4, 1);
        break;
    case 6:
        G9EnemyPart_SetHitFlag(core, 5, 1);
        break;
    }
}
