// FUN_overlay_22__021982d8 - readable. matched: src/ov022/FUN_overlay_22__021982d8.c
/* Schedule a 9-tile arena floor hazard wave using pattern or randomized delays. */
#define OV_SELF_021982D8
#include "psz_ov022.h"

void BossMech_CoreStartGridWave(unsigned char *self, const signed char *selection) {
    int a = selection[0], b, i;
    unsigned char *config;
    if (a < 0 || a >= 8) return;
    b = selection[1];
    if (b < 0 || b >= 4) return;
    config = *OV_PTR(unsigned char **, (*OV_PTR(unsigned char **, (self + 8)) + 60));
    if (*OV_PTR(signed char *, (config + 4)) == 0) {
        int delay = 0;
        const signed char *order = g_BossMech_GridPatternOrders[a];
        const signed char *indices = g_BossMech_GridPatternIndices[b];
        int step = *OV_PTR(signed char *, (config + 3));
        for (i = 0; i < 9; i++) {
            BossMech_CoreArmGridSlot(self, order[indices[i]], 1, delay);
            delay += step;
        }
    } else {
        for (i = 0; i < 9; i++) {
            unsigned int r = FieldRand_Mod(9);
            int step;
            config = *OV_PTR(unsigned char **, (*OV_PTR(unsigned char **, (self + 8)) + 60));
            step = *OV_PTR(signed char *, (config + 3));
            BossMech_CoreArmGridSlot(self, i, 1, r * step);
        }
    }
    *(int *)(self + 320) = 0;
}
