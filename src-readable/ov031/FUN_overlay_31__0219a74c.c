// FUN_overlay_31__0219a74c - readable. matched: src/ov031/FUN_overlay_31__0219a74c.c
/* Return the initial entry state pointer for the Blade AI state machine. */
#define OV_SELF_0219A74C
#include "psz_ov031.h"

void *BossMother_BladeAiGetEntryState(BossMotherBladeAi *ai)
{
    return ai->st_entry;
}
