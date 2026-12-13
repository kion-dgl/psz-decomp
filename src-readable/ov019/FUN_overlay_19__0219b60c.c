// FUN_overlay_19__0219b60c - readable. matched: src/ov019/FUN_overlay_19__0219b60c.c
/* Return 1 if Dark Falz should fire its mega beam (random roll and a player inside the forward cone). */
#define OV_SELF_0219B60C
#include "psz_ov019.h"

int BossDarkFalz_AiShouldFireMegaBeam(unsigned char *ai_ctrl)
{
    int cone_thresh;
    unsigned int roll_bound;

    if (OV_S8_AT(ai_ctrl, 100) == 4)
        return 0;
    roll_bound = 5;
    if (OV_S32_AT(ai_ctrl, 144) == 1)
        roll_bound *= 3;
    if (StageActor_RandRange(OV_VPTR_AT(ai_ctrl, 4), roll_bound))
        return 0;
    cone_thresh = 2896;
    return BossDarkFalz_AiHasPlayerInFrontCone(ai_ctrl, &cone_thresh);
}
