// FUN_overlay_19__021980c4 - readable. matched: src/ov019/FUN_overlay_19__021980c4.c
/* Allocate a 156-byte Dark Falz AI controller and construct it. */
#define OV_SELF_021980C4
#include "psz_ov019.h"

void *BossDarkFalz_CreateAi(void)
{
    void *ai_ctrl = psz_new(156);
    if (ai_ctrl)
        return BossDarkFalz_AiCtor(ai_ctrl);
    return ai_ctrl;
}
