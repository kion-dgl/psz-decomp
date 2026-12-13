// FUN_overlay_31__0219bff8 - readable. matched: src/ov031/FUN_overlay_31__0219bff8.c
/* Return the initial intro state pointer for the Mother Core AI state machine. */
#define OV_SELF_0219BFF8
#include "psz_ov031.h"

void *BossMother_CoreAiGetIntroState(BossMotherCoreAi *ai)
{
    return ai->st_intro;
}
