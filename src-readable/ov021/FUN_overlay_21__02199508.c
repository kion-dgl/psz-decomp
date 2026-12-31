// FUN_overlay_21__02199508 - readable. matched: src/ov021/FUN_overlay_21__02199508.c
/* Find the closest valid foot-collider world position to a query reference point. */
#define OV_SELF_02199508
#include "psz_ov021.h"

int BossOctoDiablo_FindNearestFootPoint(char *self, BossOctoVec3 *outPos, int *outVal, void *a3) {
    BossOctoVec3 refPos, bestPos, tmp, cand, diff;
    const int *list;
    int *entry;
    int bestDist, bestVal;
    int found = 0;
    int count, i;

    G10_ActorGetWorldPos(a3, &refPos);
    bestPos = g_BossOctoDiablo_ZeroVec;
    bestVal = bestDist = g_BossOctoDiablo_FxZero;

    if (OV_S32_AT(self, 0xd4) == 0) {
        list = g_BossOctoDiablo_StaticParam_021a0024;
        count = 8;
    } else {
        list = g_BossOctoDiablo_StaticParam_021a000c;
        count = 6;
    }

    for (i = 0; i < count; i++) {
        short flags;
        unsigned b1, b2;
        void *obj;
        int dist;

        entry = G9Actor_GetFootColEntry(self, list[i]);
        flags = OV_S16_AT(entry, 0x20);
        b1 = (flags & 1) != 0;
        if (!b1) continue;
        b2 = (flags & 2) != 0;
        if (!b2) continue;

        obj = ColTable_GetShapeGeom(ColliderMgr_GetInstance(), entry[0], 0);
        if (!obj) continue;

        ColShape_ComputeAabb(obj, &tmp);
        cand.x = tmp.x;
        cand.y = 0;
        cand.z = tmp.y;
        G10_Vec3Sub(&diff, &cand, &refPos);
        dist = VecFx32_LengthV5(&diff);

        if (found) {
            unsigned closer = (dist < bestDist);
            if (!closer) continue;
        }
        bestDist = dist;
        bestPos = cand;
        found = 1;
        bestVal = tmp.z;
    }

    if (found) {
        *outPos = bestPos;
        *outVal = bestVal;
    }
    return found;
}
