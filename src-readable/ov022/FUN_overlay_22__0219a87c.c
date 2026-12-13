// FUN_overlay_22__0219a87c - readable. matched: src/ov022/FUN_overlay_22__0219a87c.c
/* Sample a random arena waypoint at least minimum Manhattan distance from the sub-actor. */
#define OV_SELF_0219A87C
#include "psz_ov022.h"

int BossMech_SubPickDistantTile(int *self, signed char *outX, signed char *outY, int minimum) {
    int x = (signed char)((self[4] + 2048) / 4096);
    int y = (signed char)((self[6] + 2048) / 4096);
    signed char randomX = 0, randomY = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (BossMech_CtrlPickRandomTile(OV_VPTR(self[2]), &randomX, &randomY) == 1 &&
            BossMech_ManhattanDist2D(x, y, randomX, randomY) >= minimum) {
            break;
        }
    }
    *outX = randomX;
    *outY = randomY;
    return 1;
}
