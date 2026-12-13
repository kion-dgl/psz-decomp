// FUN_overlay_22__021a0960 - readable. matched: src/ov022/FUN_overlay_22__021a0960.c
/* Free the boss defeat phase state object. */
#define OV_SELF_021A0960
#include "psz_ov022.h"

char *BossMech_PhaseDefeatDelDtor(char *self)
{
    psz_delete(self);
    return self;
}
