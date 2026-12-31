// FUN_overlay_31__021996a8 - readable. matched: src/ov031/FUN_overlay_31__021996a8.c
/* Allocate and construct the Blade AI state machine controller. */
#define OV_SELF_021996A8
#include "psz_ov031.h"

void *BossMother_BladeCreateAi(void)
{
    void *ai = psz_new(0x64);

    if (ai)
        return BossMother_BladeAiCtor(ai);
    return ai;
}
