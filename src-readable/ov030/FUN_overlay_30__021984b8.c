// FUN_overlay_30__021984b8 - readable. matched: src/ov030/FUN_overlay_30__021984b8.c
/* Base destructor for an Eulid actor. */
#define OV_SELF_021984B8
#include "psz_ov030.h"

char *EnemyShrine_EulidActorDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
