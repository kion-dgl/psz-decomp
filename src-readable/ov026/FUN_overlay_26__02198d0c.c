// FUN_overlay_26__02198d0c - readable. matched: src/ov026/FUN_overlay_26__02198d0c.c
/* Allocate and construct a Reyhound AI controller. */
#define OV_SELF_02198D0C
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_RIOH_REYHOUND_AI_SIZE);
    if (ai_ctrl)
        return EnemyRioh_ReyhoundAiCtor(ai_ctrl);
    return ai_ctrl;
}
