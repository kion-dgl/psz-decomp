// FUN_overlay_22__021a01d4 - readable. matched: src/ov022/FUN_overlay_22__021a01d4.c
/* Construct the split-twins phase state object with its vtable. */
#define OV_SELF_021A01D4
#include "psz_ov022.h"

void *BossMech_PhaseSplitCtor(unsigned int *self)
{
    BossMech_PhaseBaseCtor(self);
    self[0]=((unsigned int)g_BossMech_PhaseSplitVtable);
    return self;
}
