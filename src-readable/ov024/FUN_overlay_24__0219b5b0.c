// FUN_overlay_24__0219b5b0 - readable. matched: src/ov024/FUN_overlay_24__0219b5b0.c
/* Allocate and construct the Hyena AI state controller. */
#define OV_SELF_0219B5B0
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaActor_CreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_GURHACIA_HYENA_AI_SIZE);
    if (ai_ctrl)
        return EnemyGurhacia_HyenaAi_Ctor(ai_ctrl);
    return ai_ctrl;
}
