// FUN_overlay_29__0219a4fc - readable. matched: src/ov029/FUN_overlay_29__0219a4fc.c
/* Initialize an Arkzein homing orb slot to idle with invalid handles and zero vectors. */
#define OV_SELF_0219A4FC
#include "psz_ov029.h"

void *EnemyArca_ArkzeinOrbSlotCtor(EnemyArcaArkzeinOrb *slot)
{
    slot->timer = 0;
    slot->col_handle = ENEMY_ARCA_HANDLE_NONE;
    slot->aux_col_handle = ENEMY_ARCA_HANDLE_NONE;
    slot->fx_handle = ENEMY_ARCA_HANDLE_NONE;
    vec3_set(&slot->pos, 0, 0, 0);
    vec3_set(&slot->dir, 0, 0, 0);
    return slot;
}
