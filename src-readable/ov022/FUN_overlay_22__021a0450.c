// FUN_overlay_22__021a0450 - readable. matched: src/ov022/FUN_overlay_22__021a0450.c
/* Update boss HP ratio and select the active difficulty-scaled parameter tier. */
#define OV_SELF_021A0450
#include "psz_ov022.h"

void BossMech_CtrlRefreshHpTuning(unsigned char *self) {
    unsigned char *owner = *OV_PTR(unsigned char **, (self + 4));
    BossMechDifficultyRow *row;
    signed char *a;
    signed char *b;
    int ratio;
    if (owner) {
        short *target_z = (short *)(owner + 24);
        int *param_c = (int *)(owner + 52);
        if (target_z && param_c) {
            *(int *)(self + 96) = (*param_c << 12) / *target_z;
        }
    }
    row = &g_BossMech_DifficultyTable[g_DifficultyState[0xd]];
    a = row->a;
    b = row->b;
    ratio = *(int *)(self + 96);
    self[0x40] = b[0] + (a[0] - b[0]) * ratio / 4096;
    self[0x41] = b[1] + (a[1] - b[1]) * ratio / 4096;
    self[0x42] = b[2] + (a[2] - b[2]) * ratio / 4096;
    self[0x43] = b[3] + (a[3] - b[3]) * ratio / 4096;
    self[0x44] = b[4] + (a[4] - b[4]) * ratio / 4096;
    self[0x45] = b[5] + (a[5] - b[5]) * ratio / 4096;
}
