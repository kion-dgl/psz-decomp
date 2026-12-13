// FUN_overlay_31__0219b08c - readable. matched: src/ov031/FUN_overlay_31__0219b08c.c
/* Allocate and construct the Mother Core AI state machine controller. */
#define OV_SELF_0219B08C
#include "psz_ov031.h"

void *BossMother_CoreCreateAi(void)
{
    void *ai = psz_new(112);

    if (ai)
        return BossMother_CoreAiCtor(ai);
    return ai;
}
