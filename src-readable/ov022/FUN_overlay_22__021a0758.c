// FUN_overlay_22__021a0758 - readable. matched: src/ov022/FUN_overlay_22__021a0758.c
/* Free the boss intro phase state object. */
#define OV_SELF_021A0758
#include "psz_ov022.h"

char *BossMech_PhaseIntroDelDtor(char *self)
{
    psz_delete(self);
    return self;
}
