// FUN_overlay_22__02198000 - readable. matched: src/ov022/FUN_overlay_22__02198000.c
/* Construct the Humilias core sub-actor, initializing all 9 floor-grid slots and timers. */
#define OV_SELF_02198000
#include "psz_ov022.h"

void *BossMech_CoreCtor(unsigned char *self, void *owner, void *data, void *record) {
    unsigned char *p;
    BossMech_SubBaseCtor(self, owner, data, record);
    *OV_PTR(unsigned int **, self) = g_BossMech_CoreVtable;
    p = self + 92;
    do {
        BossMech_GridSlotInit(p);
        p[20] = 0;
        p[21] = 0;
        p += 24;
    } while (p < self + 308);
    self[0x134] = 0;
    self[0x135] = 0;
    self[0x136] = 0;
    self[0x137] = 0;
    self[0x138] = 0;
    *(short *)(self + 314) = 0;
    *(int *)(self + 316) = 0;
    *(int *)(self + 320) = 0;
    *(int *)(self + 324) = 4;
    *(int *)(self + 328) = 0;
    BossMech_CoreCmdInit(self + 332);
    *(int *)(self + 316) = 30 * (*OV_PTR(signed char **, ((*(char **)(self + 8)) + 60)))[5];
    BossMech_SubSetVisible(self, 0);
    BossMech_SubSetHitFlags(self, 0);
    return self;
}
