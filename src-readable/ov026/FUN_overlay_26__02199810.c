// FUN_overlay_26__02199810 - readable. matched: src/ov026/FUN_overlay_26__02199810.c
/* Destruct and free the Hildegigas actor instance. */
#define OV_SELF_02199810
#include "psz_ov026.h"

void *EnemyRioh_HildegigasDeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
