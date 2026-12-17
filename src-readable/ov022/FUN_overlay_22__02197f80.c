// FUN_overlay_22__02197f80 - readable. matched: src/ov022/FUN_overlay_22__02197f80.c
/* Allocate and construct the Humilias core sub-actor with static part metadata. */
#define OV_SELF_02197F80
#include "psz_ov022.h"

void *BossMech_CoreCreate(void *owner, void *data) {
    unsigned f = g_BossMech_CoreInitFlags[1];
    void *p;
    if (!(f & 1)) {
        g_BossMech_CoreStaticData[3] = 2;
        g_BossMech_CoreStaticData[4] = 5;
        g_BossMech_CoreStaticData[5] = (int)g_BossMech_CorePartIndices;
        g_BossMech_CoreStaticData[6] = 4;
        g_BossMech_CoreInitFlags[1] = f | 1;
    }
    p = psz_new(340);
    if (p) p = BossMech_CoreCtor(p, owner, data, g_BossMech_CorePartDesc);
    return p;
}
