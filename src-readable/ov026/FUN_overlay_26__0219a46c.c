// FUN_overlay_26__0219a46c - readable. matched: src/ov026/FUN_overlay_26__0219a46c.c
/* Allocate and construct a Stagg AI controller. */
#define OV_SELF_0219A46C
#include "psz_ov026.h"

void *EnemyRioh_StaggCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_RIOH_STAGG_AI_SIZE);
    if (ai_ctrl)
        return EnemyRioh_StaggAiCtor(ai_ctrl);
    return ai_ctrl;
}
