// FUN_overlay_19__02199cdc - readable. matched: src/ov019/FUN_overlay_19__02199cdc.c
/* Subtract damage from an orbiting prison orb and transition it to shatter state 3 when depleted. */
#define OV_SELF_02199CDC
#include "psz_ov019.h"

void BossDarkFalz_OrbitOrbApplyDamage(int *orb, void *actor, int damage)
{
    orb[24] -= damage;
    if (orb[24] <= 0) {
        int invalid_id;
        orb[9] = 3;
        invalid_id = g_BossDarkFalz_InvalidCollider;
        if (orb[14] != invalid_id) {
            ColliderPool_ReleaseSlot(actor, orb[14]);
            orb[14] = invalid_id;
        }
        StageAudio_PlayCueAtPos(actor, 29, 15, orb + 3, 1);
    }
}
