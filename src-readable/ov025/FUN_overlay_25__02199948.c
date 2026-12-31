// FUN_overlay_25__02199948 - readable. matched: src/ov025/FUN_overlay_25__02199948.c
/* Allocate and construct the Frog AI state controller. */
#define OV_SELF_02199948
#include "psz_ov025.h"

void *EnemyOzette_FrogCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_OZETTE_FROG_AI_SIZE);
    if (ai_ctrl)
        return EnemyOzette_FrogAiCtor(ai_ctrl);
    return ai_ctrl;
}
