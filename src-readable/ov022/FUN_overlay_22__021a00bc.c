// FUN_overlay_22__021a00bc - readable. matched: src/ov022/FUN_overlay_22__021a00bc.c
/* Construct the BossMech stage controller and allocate its four phase state objects. */
#define OV_SELF_021A00BC
#include "psz_ov022.h"

void *BossMech_CtrlCtor(int *self) {
    void *p;
    StageStateHost_CtorA(self);
    self[0]=((unsigned int)g_BossMech_CtrlVtable);
    self[12]=0;self[13]=0;self[14]=0;
    self[15] = (int)(OV_CPTR(g_BossMech_DifficultyTable) + 20 * OV_S8_AT(g_DifficultyState, 13));
    self[18] = 0; self[19] = 0; self[20] = 0; self[21] = 0; self[22] = 0;
    OV_S16_AT(self, 0x5c) = 0;
    self[24] = 4096; self[25] = 0; self[26] = 0; self[27] = 0; self[28] = 0;
    BossMech_CtrlCopyParams6(self + 16, OV_CPTR(g_BossMech_DifficultyTable) + 20 * OV_S8_AT(g_DifficultyState, 13) + 8);
    p=psz_new(12);
    if(p) p=BossMech_PhaseIntroCtor(p);
    self[25]=(int)p;
    p=psz_new(16);
    if(p) p=BossMech_PhaseDefeatCtor(p);
    self[26]=(int)p;
    p=psz_new(12);
    if(p) p=BossMech_PhaseCombinedCtor(p);
    self[27]=(int)p;
    p=psz_new(12);
    if(p) p=BossMech_PhaseSplitCtor(p);
    self[28]=(int)p;
    return self;
}
