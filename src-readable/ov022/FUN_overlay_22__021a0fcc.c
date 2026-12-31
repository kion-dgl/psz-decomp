// FUN_overlay_22__021a0fcc - readable. matched: src/ov022/FUN_overlay_22__021a0fcc.c
/* Zero-initialize null member-function entries in Chaos's state table. */
#define OV_SELF_021A0FCC
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_InitChaosStateTable(void) {
    BossMechPair v = g_StaticZeroPair64;
    g_BossMech_ChaosStateTable[0] = v;
    g_BossMech_ChaosStateTable[1] = v;
    g_BossMech_ChaosStateTable[2] = v;
    g_BossMech_ChaosStateTable[8] = v;
    g_BossMech_ChaosStateTable[10] = v;
    g_BossMech_ChaosStateTail[3] = v;
    g_BossMech_ChaosStateTail[12] = v;
}

#ifdef __cplusplus
}
#endif
