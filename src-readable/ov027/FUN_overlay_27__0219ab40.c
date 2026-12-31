// FUN_overlay_27__0219ab40 - readable. matched: src/ov027/FUN_overlay_27__0219ab40.c
/* Deleting destructor for the Bat actor. */
#define OV_SELF_0219AB40
#include "psz_ov027.h"

char *EnemyMakara_BatDelDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
