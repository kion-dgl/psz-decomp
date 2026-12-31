// FUN_overlay_26__0219867c - readable. matched: src/ov026/FUN_overlay_26__0219867c.c
/* Destruct and free the Usanny actor instance. */
#define OV_SELF_0219867C
#include "psz_ov026.h"

void *EnemyRioh_UsannyDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
