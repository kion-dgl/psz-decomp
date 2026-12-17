// FUN_overlay_19__02199c7c - readable. matched: src/ov019/FUN_overlay_19__02199c7c.c
/* Release an orbiting orb's visual effects, collider slot, boss part hitbox, and minimap marker. */
#define OV_SELF_02199C7C
#include "psz_ov019.h"

void BossDarkFalz_OrbitOrbCleanup(int *orb, void *actor)
{
    int invalid_id;

    if (orb[12] != -1) {
        FieldHandleTable_ReleaseEntry(actor, orb[12]);
        orb[12] = -1;
    }
    if (orb[13] != -1) {
        FieldHandleTable_ReleaseEntry(actor, orb[13]);
        orb[13] = -1;
    }
    invalid_id = g_BossDarkFalz_InvalidCollider;
    if (orb[14] != invalid_id) {
        ColliderPool_ReleaseSlot(actor, orb[14]);
        orb[14] = invalid_id;
    }
    G9EnemyPart_SetHitFlag(actor, orb[15], 0);
    FieldHud_MinimapClearGroupBSlot(FieldHud_MinimapGetInstance(), orb[10] + 1);
}
