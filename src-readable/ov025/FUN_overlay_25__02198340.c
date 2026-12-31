// FUN_overlay_25__02198340 - readable. matched: src/ov025/FUN_overlay_25__02198340.c
/* Allocate and construct the Roc AI state controller. */
#define OV_SELF_02198340
#include "psz_ov025.h"

void *EnemyOzette_RocCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_OZETTE_ROC_AI_SIZE);
    if (ai_ctrl)
        return EnemyOzette_RocAiCtor(ai_ctrl);
    return ai_ctrl;
}
