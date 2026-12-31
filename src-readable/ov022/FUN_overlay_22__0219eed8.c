// FUN_overlay_22__0219eed8 - readable. matched: src/ov022/FUN_overlay_22__0219eed8.c
/* Free the split-phase stage state object. */
#define OV_SELF_0219EED8
#include "psz_ov022.h"

char *BossMech_PhaseSplitDelDtor(char *self)
{
    psz_delete(self);
    return self;
}
