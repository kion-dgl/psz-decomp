// FUN_overlay_22__021a01c0 - readable. matched: src/ov022/FUN_overlay_22__021a01c0.c
/* Construct the combined-mech phase state object with its vtable. */
#define OV_SELF_021A01C0
#include "psz_ov022.h"

void *BossMech_PhaseCombinedCtor(unsigned int *self)
{
    BossMech_PhaseBaseCtor(self);
    self[0]=((unsigned int)g_BossMech_PhaseCombinedVtable);
    return self;
}
