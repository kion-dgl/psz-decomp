// FUN_overlay_29__0219a4dc - readable. matched: src/ov029/FUN_overlay_29__0219a4dc.c
/* Initialize an Arkzein missile slot to idle with invalid effect and collider handles. */
#define OV_SELF_0219A4DC
#include "psz_ov029.h"

void *EnemyArca_ArkzeinMissileSlotCtor(EnemyArcaArkzeinMissile *slot)
{
    slot->timer = 0;
    slot->fx_handle = ENEMY_ARCA_HANDLE_NONE;
    slot->col_handle = ENEMY_ARCA_HANDLE_NONE;
    vec3_set(&slot->vel, 0, 0, 0);
    return slot;
}
