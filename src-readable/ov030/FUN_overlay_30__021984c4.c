// FUN_overlay_30__021984c4 - readable. matched: src/ov030/FUN_overlay_30__021984c4.c
/* Deleting destructor for an Eulid actor. */
#define OV_SELF_021984C4
#include "psz_ov030.h"

char *EnemyShrine_EulidActorDelDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
