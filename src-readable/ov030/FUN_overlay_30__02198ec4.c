// FUN_overlay_30__02198ec4 - readable. matched: src/ov030/FUN_overlay_30__02198ec4.c
/* Deleting destructor for an Eulad actor. */
#define OV_SELF_02198EC4
#include "psz_ov030.h"

char *EnemyShrine_EuladActorDelDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
