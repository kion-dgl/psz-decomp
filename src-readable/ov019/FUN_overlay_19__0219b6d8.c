// FUN_overlay_19__0219b6d8 - readable. matched: src/ov019/FUN_overlay_19__0219b6d8.c
/* Return 1 if Dark Falz should perform an idle/taunt command (1-in-2 roll when not already repeating). */
#define OV_SELF_0219B6D8
#include "psz_ov019.h"

int BossDarkFalz_AiShouldIdleTaunt(char *ai_ctrl)
{
    if (OV_S8_AT(ai_ctrl, 0x64) == 15)
        return 0;
    return StageActor_RandRange(OV_VPTR_AT(ai_ctrl, 4), 2) == 0;
}
