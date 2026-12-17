// FUN_overlay_22__0219ee04 - readable. matched: src/ov022/FUN_overlay_22__0219ee04.c
/* Free the combined-phase stage state object. */
#define OV_SELF_0219EE04
#include "psz_ov022.h"

char *BossMech_PhaseCombinedDelDtor(char *self)
{
    psz_delete(self);
    return self;
}
