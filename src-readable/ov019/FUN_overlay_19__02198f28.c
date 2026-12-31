// FUN_overlay_19__02198f28 - readable. matched: src/ov019/FUN_overlay_19__02198f28.c
/* Release the trail effect, explosion effect, and ground hitbox handles owned by a meteor. */
#define OV_SELF_02198F28
#include "psz_ov019.h"

void BossDarkFalz_MeteorCleanup(int *meteor, void *actor)
{
    if (meteor[12] != -1) {
        FieldHandleTable_ReleaseEntry(actor, meteor[12]);
        meteor[12] = -1;
    }
    if (meteor[13] != -1) {
        FieldHandleTable_ReleaseEntry(actor, meteor[13]);
        meteor[13] = -1;
    }
    if (meteor[14] != g_BossDarkFalz_InvalidCollider)
        ColliderPool_ReleaseSlot(actor, meteor[14]);
}
