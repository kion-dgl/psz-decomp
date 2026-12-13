// FUN_overlay_19__0219b5b8 - readable. matched: src/ov019/FUN_overlay_19__0219b5b8.c
/* Return 1 if airborne Dark Falz should descend back to ground level (1-in-8 roll). */
#define OV_SELF_0219B5B8
#include "psz_ov019.h"

int BossDarkFalz_AiShouldDescend(char *ai_ctrl)
{
    if (OV_S8_AT(ai_ctrl, 0x64) == 11)
        return 0;
    return StageActor_RandRange(OV_VPTR_AT(ai_ctrl, 4), 8) == 0;
}
