// FUN_overlay_24__02198dd8 - readable. matched: src/ov024/FUN_overlay_24__02198dd8.c
/* Allocate and construct the Snake AI state controller. */
#define OV_SELF_02198DD8
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeActor_CreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_GURHACIA_SNAKE_AI_SIZE);
    if (ai_ctrl)
        return EnemyGurhacia_SnakeAi_Ctor(ai_ctrl);
    return ai_ctrl;
}
