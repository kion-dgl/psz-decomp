// FUN_overlay_25__02198b7c - readable. matched: src/ov025/FUN_overlay_25__02198b7c.c
/* Allocate and construct the Seal AI state controller. */
#define OV_SELF_02198B7C
#include "psz_ov025.h"

void *EnemyOzette_SealCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_OZETTE_SEAL_AI_SIZE);
    if (ai_ctrl)
        return EnemyOzette_SealAiCtor(ai_ctrl);
    return ai_ctrl;
}
