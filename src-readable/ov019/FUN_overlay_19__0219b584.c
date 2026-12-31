// FUN_overlay_19__0219b584 - readable. matched: src/ov019/FUN_overlay_19__0219b584.c
/* Return 1 if Dark Falz should ascend into aerial phase (below 50% HP, not just descended, 1-in-4 roll). */
#define OV_SELF_0219B584
#include "psz_ov019.h"

int BossDarkFalz_AiShouldAscend(unsigned int *ai_ctrl)
{
    if (OV_S8_AT(ai_ctrl, 100) == 12)
        return 0;
    if ((ai_ctrl[34] & 2) == 0)
        return 0;
    if (StageActor_RandRange(OV_VPTR(ai_ctrl[1]), 4) == 0)
        return 1;
    return 0;
}
