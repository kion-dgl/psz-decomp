// FUN_overlay_29__02199604 - readable. matched: src/ov029/FUN_overlay_29__02199604.c
/* Return the vertical lock-on target offset for a Korse actor. */
#define OV_SELF_02199604
#include "psz_ov029.h"

void EnemyArca_KorseGetLockOnHeight(void *actor, void *unused_ctx, int *out_height)
{
    *out_height = ENEMY_ARCA_KORSE_LOCK_HEIGHT;
}
