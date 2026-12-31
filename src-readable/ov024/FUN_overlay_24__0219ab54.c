// FUN_overlay_24__0219ab54 - readable. matched: src/ov024/FUN_overlay_24__0219ab54.c
/* Allocate and construct the Vulture AI state controller. */
#define OV_SELF_0219AB54
#include "psz_ov024.h"

void *EnemyGurhacia_VultureActor_CreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_GURHACIA_VULTURE_AI_SIZE);
    if (ai_ctrl)
        return EnemyGurhacia_VultureAi_Ctor(ai_ctrl);
    return ai_ctrl;
}
