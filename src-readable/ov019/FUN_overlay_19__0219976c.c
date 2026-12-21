// FUN_overlay_19__0219976c - readable. matched: src/ov019/FUN_overlay_19__0219976c.c
/* Release the beam visual, muzzle visual, and oriented box collider handles owned by a laser beam. */
#define OV_SELF_0219976C
#include "psz_ov019.h"

void BossDarkFalz_BeamCleanup(int *beam, void *actor)
{
    int invalid_id;

    if (beam[12] != -1) {
        FieldHandleTable_ReleaseEntry(actor, beam[12]);
        beam[12] = -1;
    }
    if (beam[13] != -1) {
        FieldHandleTable_ReleaseEntry(actor, beam[13]);
        beam[13] = -1;
    }
    invalid_id = g_BossDarkFalz_InvalidCollider;
    if (beam[14] != invalid_id) {
        ColliderPool_ReleaseSlot(actor, beam[14]);
        beam[14] = invalid_id;
    }
}
