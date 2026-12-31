// FUN_overlay_22__0219a278 - readable. matched: src/ov022/FUN_overlay_22__0219a278.c
/* Clamp a world position to the inner arena playfield boundary. */
#define OV_SELF_0219A278
#include "psz_ov022.h"

int BossMech_SubClampInnerPos(void *self, int *vector) {
    int bound = 0;
    int changed;
    switch (BossMech_SubGetBossKind(self)) {
    case 63:
        bound = 61440;
        break;
    case 65:
        bound = 61440;
        break;
    }
    changed = 0;
    if (vector[0] < -bound) {
        vector[0] = -bound;
        changed = 1;
    } else if (vector[0] > bound) {
        vector[0] = bound;
        changed = 1;
    }
    if (vector[1] < 0) {
        vector[1] = 0;
        changed = 1;
    }
    if (vector[2] < -bound) {
        vector[2] = -bound;
        changed = 1;
    } else if (vector[2] > bound) {
        vector[2] = bound;
        changed = 1;
    }
    return changed;
}
