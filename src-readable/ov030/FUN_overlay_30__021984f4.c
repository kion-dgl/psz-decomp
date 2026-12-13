// FUN_overlay_30__021984f4 - readable. matched: src/ov030/FUN_overlay_30__021984f4.c
/* Allocate and construct an Eulid AI controller. */
#define OV_SELF_021984F4
#include "psz_ov030.h"

void *EnemyShrine_EulidCreateAi(void)
{
    void *ai = psz_new(ENEMY_SHRINE_EULID_AI_SIZE);
    if (ai)
        return EnemyShrine_EulidAiCtor(ai);
    return ai;
}
