// FUN_overlay_25__021992dc - readable. matched: src/ov025/FUN_overlay_25__021992dc.c
/* Return the initial spawn state pointer for the Seal AI controller. */
#define OV_SELF_021992DC
#include "psz_ov025.h"

void *EnemyOzette_SealAiGetInitialState(EnemyOzetteSealAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
