// FUN_overlay_22__02199f98 - readable. matched: src/ov022/FUN_overlay_22__02199f98.c
/* Construct the shared BossMech sub-actor base with position, timers, and aura node. */
#define OV_SELF_02199F98
#include "psz_ov022.h"

void *BossMech_SubBaseCtor(int *self, void *owner, void *data, void *record) {
    const BossMechHandleSlot *d;
    *OV_PTR(void **, self) = g_BossMech_SubBaseVtable;
    self[1] = (int)owner;
    self[2] = (int)data;
    self[3] = (int)record;
    vec3_set(self + 4, 0, 0, 0);
    vec3_set(self + 7, 0, 0, 0);
    ((short *)self)[20] = 0;
    ((short *)self)[21] = 0;
    ((short *)self)[22] = 0;
    vec3_set(self + 12, 0, 0, 0);
    ((short *)self)[30] = 0;
    ((short *)self)[31] = 0;
    ((short *)self)[32] = 0;
    d = OV_PTR(const BossMechHandleSlot *, &g_InvalidColliderSlot);
    self[17] = 0;
    self[18] = 0;
    self[19] = 0;
    self[20] = 0;
    *(BossMechHandleSlot *)(self + 21) = *d;
    ((short *)self)[44] = FieldRand_Mod(65536);
    BossMech_SubSetHitFlags(self, 0);
    BossMech_SubSpawnAuraNode(self);
    return self;
}
