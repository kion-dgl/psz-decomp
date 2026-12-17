// FUN_overlay_19__02197f80 - readable. matched: src/ov019/FUN_overlay_19__02197f80.c
/* Allocate a 416-byte Dark Falz boss actor and invoke its constructor. */
#define OV_SELF_02197F80
#include "psz_ov019.h"

void *BossDarkFalz_Create(void *spawn_param)
{
    void *actor = psz_new(416);
    if (actor)
        return BossDarkFalz_Ctor(actor, spawn_param);
    return actor;
}
