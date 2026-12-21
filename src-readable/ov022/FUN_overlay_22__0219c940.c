// FUN_overlay_22__0219c940 - readable. matched: src/ov022/FUN_overlay_22__0219c940.c
/* Construct the Chaos sub-actor, initializing cooldowns, ring slots, and colliders. */
#define OV_SELF_0219C940
#include "psz_ov022.h"

void *BossMech_ChaosCtor(char *self, void *owner, void *data, void *record)
{
    char *p, *end;
    int invalid, kind, i;
    BossMech_SubBaseCtor(self, owner, data, record);
    *OV_PTR(void **, self) = &g_BossMech_ChaosVtable;
    BossMech_ChaosCmdInit(self + 90);
    p = self + 94;
    end = self + 110;
    do {
        BossMech_ChaosZero4(p);
        p += 4;
    } while (p < end);
    *(int *)(self + 112) = 0;
    p = self + 116;
    end = self + 156;
    do {
        BossMech_ChaosRingSlotInit(p);
        p += 20;
    } while (p < end);
    *(int *)(self + 156) = 1;
    *(int *)(self + 160) = 1;
    *(int *)(self + 164) = 0;
    *(int *)(self + 168) = 0;
    invalid = g_InvalidPropHandle;
    *(int *)(self + 172) = invalid;
    *(BossMechVec3 *)(self + 176) = g_ZeroVec3Const;
    *(int *)(self + 188) = 0;
    *(int *)(self + 192) = 0;
    *(int *)(self + 196) = 0;
    *(int *)(self + 200) = 0;
    *(int *)(self + 204) = invalid;
    *(int *)(self + 208) = invalid;
    BossMech_SubSetVisible(self, 1);
    BossMech_SubSetHitFlags(self, 0);
    kind = BossMech_SubGetBossKind(self);
    if (kind != 63 && kind == 65) BossMech_SubSetCollidersActive(self, 0);
    for (i = 0; i < 4; i++) *(int *)(self + 212 + 4 * i) = 0;
    return self;
}
