// FUN_overlay_19__0219b5dc - readable. matched: src/ov019/FUN_overlay_19__0219b5dc.c
/* Return 1 if grounded Dark Falz should summon or fire perimeter crystals (1-in-5 roll). */
#define OV_SELF_0219B5DC
#include "psz_ov019.h"

int BossDarkFalz_AiShouldUseCrystals(unsigned int *ai_ctrl)
{
    if (OV_S8_AT(ai_ctrl, 100) == 8)
        return 0;
    if (ai_ctrl[36] == 1)
        return 0;
    return StageActor_RandRange(OV_VPTR(ai_ctrl[1]), 5) == 0;
}
