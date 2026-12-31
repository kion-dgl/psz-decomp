// FUN_overlay_25__02198948 - readable. matched: src/ov025/FUN_overlay_25__02198948.c
/* Return the initial spawn state pointer for the Roc AI controller. */
#define OV_SELF_02198948
#include "psz_ov025.h"

void *EnemyOzette_RocAiGetInitialState(EnemyOzetteRocAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
