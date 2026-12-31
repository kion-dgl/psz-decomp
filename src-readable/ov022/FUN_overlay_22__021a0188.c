// FUN_overlay_22__021a0188 - readable. matched: src/ov022/FUN_overlay_22__021a0188.c
/* Construct the boss intro phase state object with its vtable. */
#define OV_SELF_021A0188
#include "psz_ov022.h"

void *BossMech_PhaseIntroCtor(unsigned int *self)
{
    BossMech_PhaseBaseCtor(self);
    self[0]=((unsigned int)g_BossMech_PhaseIntroVtable);
    return self;
}
