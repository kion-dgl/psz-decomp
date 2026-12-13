// FUN_overlay_27__0219b6a0 - readable. matched: src/ov027/FUN_overlay_27__0219b6a0.c
/* Deleting destructor for the Tiger actor. */
#define OV_SELF_0219B6A0
#include "psz_ov027.h"

char *EnemyMakara_TigerDelDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
