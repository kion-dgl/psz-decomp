// FUN_overlay_25__0219a3fc - readable. matched: src/ov025/FUN_overlay_25__0219a3fc.c
/* Return the initial spawn state pointer for the Frog AI controller. */
#define OV_SELF_0219A3FC
#include "psz_ov025.h"

void *EnemyOzette_FrogAiGetInitialState(EnemyOzetteFrogAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
