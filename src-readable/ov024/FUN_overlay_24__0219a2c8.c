// FUN_overlay_24__0219a2c8 - readable. matched: src/ov024/FUN_overlay_24__0219a2c8.c
/* Allocate and construct the Lizard AI state controller. */
#define OV_SELF_0219A2C8
#include "psz_ov024.h"

void *EnemyGurhacia_LizardActor_CreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_GURHACIA_LIZARD_AI_SIZE);
    if (ai_ctrl)
        return EnemyGurhacia_LizardAi_Ctor(ai_ctrl);
    return ai_ctrl;
}
