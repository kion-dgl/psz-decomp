// FUN_overlay_22__021a0f84 - readable. matched: src/ov022/FUN_overlay_22__021a0f84.c
/* Zero-initialize null member-function entries in Mobius's state table. */
#define OV_SELF_021A0F84
#include "psz_ov022.h"

void BossMech_InitMobiusStateTable(void) {
    BossMechPair pair = g_StaticZeroPair64;
    g_BossMech_MobiusStateInit.p04 = pair;
    g_BossMech_MobiusStateInit.p0c = pair;
    g_BossMech_MobiusStateInit.p14 = pair;
    g_BossMech_MobiusStateInit.p44 = pair;
    g_BossMech_MobiusStateInit.p4c = pair;
    g_BossMech_MobiusStateInit.p60 = pair;
    g_BossMech_MobiusStateInit.p7c = pair;
    g_BossMech_MobiusStateInit.pb4 = pair;
    g_BossMech_MobiusStateInit.pd0 = pair;
    g_BossMech_MobiusStateInit.pec = pair;
}
