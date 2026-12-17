// FUN_overlay_24__02198f60 - readable. matched: src/ov024/FUN_overlay_24__02198f60.c
/* Allocate and construct the Lion AI state controller. */
#define OV_SELF_02198F60
#include "psz_ov024.h"

void *EnemyGurhacia_LionActor_CreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_GURHACIA_LION_AI_SIZE);
    if (ai_ctrl)
        return EnemyGurhacia_LionAi_Ctor(ai_ctrl);
    return ai_ctrl;
}
