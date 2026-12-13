// FUN_overlay_19__02199284 - readable. matched: src/ov019/FUN_overlay_19__02199284.c
/* Release all three visual effect handles and both hitbox slots owned by a ground-pillar sub-object. */
#define OV_SELF_02199284
#include "psz_ov019.h"

void BossDarkFalz_GroundPillarCleanup(int *pillar, void *actor)
{
    int invalid_id;

    if (pillar[12] != -1) {
        FieldHandleTable_ReleaseEntry(actor, pillar[12]);
        pillar[12] = -1;
    }
    if (pillar[13] != -1) {
        FieldHandleTable_ReleaseEntry(actor, pillar[13]);
        pillar[13] = -1;
    }
    if (pillar[14] != -1) {
        FieldHandleTable_ReleaseEntry(actor, pillar[14]);
        pillar[14] = -1;
    }
    invalid_id = g_BossDarkFalz_InvalidCollider;
    if (pillar[15] != invalid_id) {
        ColliderPool_ReleaseSlot(actor, pillar[15]);
        pillar[15] = invalid_id;
    }
    if (pillar[16] != invalid_id) {
        ColliderPool_ReleaseSlot(actor, pillar[16]);
        pillar[16] = invalid_id;
    }
}
