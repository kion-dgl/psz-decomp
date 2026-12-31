// FUN_overlay_27__02199868 - readable. matched: src/ov027/FUN_overlay_27__02199868.c
/* Deleting destructor for the Armadillo actor. */
#define OV_SELF_02199868
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloDelDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
