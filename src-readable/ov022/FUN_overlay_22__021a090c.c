// FUN_overlay_22__021a090c - readable. matched: src/ov022/FUN_overlay_22__021a090c.c
/* Wait for the Humilias defeat timer, hide sub-actors, and finish the boss fight. */
#define OV_SELF_021A090C
#include "psz_ov022.h"

void BossMech_DefeatHumiliasUpdate(int *p, int *owner, int *parent) {
    int t = *OV_PTR(signed char *, parent[15]);
    int limit;
    if (t && t == 1) limit = 210;
    else limit = 90;
    if (p[3] >= limit) {
        BossMech_SubSetVisible(OV_VPTR(parent[14]), 0);
        BossMech_SubSetVisible(OV_VPTR(parent[13]), 0);
        owner[37] |= 0x10000;
        StageStateMachine_QueueDefault(parent);
    } else
        p[3]++;
}
