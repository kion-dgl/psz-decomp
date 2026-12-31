// FUN_overlay_22__021a01ac - readable. matched: src/ov022/FUN_overlay_22__021a01ac.c
/* Construct the boss defeat phase state object with its vtable. */
#define OV_SELF_021A01AC
#include "psz_ov022.h"

void *BossMech_PhaseDefeatCtor(unsigned int *self)
{
    BossMech_PhaseBaseCtor(self);
    self[0]=((unsigned int)g_BossMech_PhaseDefeatVtable);
    return self;
}
