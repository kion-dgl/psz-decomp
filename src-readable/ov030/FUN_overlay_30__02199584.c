// FUN_overlay_30__02199584 - readable. matched: src/ov030/FUN_overlay_30__02199584.c
/* Post-update hook for Phobos: tick its thrown boomerang blade. */
#define OV_SELF_02199584
#include "psz_ov030.h"

void EnemyShrine_PhobosPostUpdate(void *actor)
{
    EnemyShrine_PhobosBladeTick(actor);
}
