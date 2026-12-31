// FUN_overlay_19__0219b6a4 - readable. matched: src/ov019/FUN_overlay_19__0219b6a4.c
/* Return 1 if Dark Falz should cast ground pillars (1-in-3 roll and a player in front hemisphere). */
#define OV_SELF_0219B6A4
#include "psz_ov019.h"

int BossDarkFalz_AiShouldCastPillar(unsigned int *ai_ctrl)
{
    int cone_thresh;

    if (OV_S8_AT(ai_ctrl, 100) == 7)
        return 0;
    if (StageActor_RandRange(OV_VPTR(ai_ctrl[1]), 3))
        return 0;
    cone_thresh = 0;
    return BossDarkFalz_AiHasPlayerInFrontCone(ai_ctrl, &cone_thresh);
}
