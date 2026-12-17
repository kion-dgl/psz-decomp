// FUN_overlay_22__0219a72c - readable. matched: src/ov022/FUN_overlay_22__0219a72c.c
/* Find the closest living player within the given squared distance limit. */
#define OV_SELF_0219A72C
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_FindNearestPlayer(int *self, int limit)
{
    enum { BOSSMECH_E0 = 0, BOSSMECH_E1 = 1 };
    int best = -1, pass, index;

    for (pass = 0; pass < 2 && best == -1; pass++) {
        for (index = 0; index < 4; index++) {
            BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(index, 1));
            if (player) {
                int dx, dz, distance;
                unsigned xSquared, zSquared;
                if (pass != 1) {
                    if (((player->v16() == 3) ? BOSSMECH_E1 : BOSSMECH_E0))
                        continue;
                }
                dz = ((int *)player)[47] - self[6];
                dx = ((int *)player)[45] - self[4];
                xSquared = (unsigned)(((long long)dx * dx + 2048) >> 12);
                zSquared = (unsigned)(((long long)dz * dz + 2048) >> 12);
                distance = (int)(xSquared + zSquared);
                if (limit > distance) {
                    best = index;
                    limit = distance;
                }
            }
        }
    }
    return best;
}

#ifdef __cplusplus
}
#endif
