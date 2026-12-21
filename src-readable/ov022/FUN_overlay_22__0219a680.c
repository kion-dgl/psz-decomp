// FUN_overlay_22__0219a680 - readable. matched: src/ov022/FUN_overlay_22__0219a680.c
/* Pick a random living party player slot index, or return -1 if none are alive. */
#define OV_SELF_0219A680
#include "psz_ov022.h"

int BossMech_PickRandomPlayer(void)
{
    int count = 0, i = 0, indices[4];
    for (; i < 4; i++) {
        if (BossMech_FindActivePlayer(i, 1)) {
            indices[count] = i;
            count++;
        }
    }
    if (count) return indices[FieldRand_Mod(count)];
    return -1;
}
