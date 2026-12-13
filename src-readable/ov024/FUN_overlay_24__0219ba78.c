// FUN_overlay_24__0219ba78 - readable. matched: src/ov024/FUN_overlay_24__0219ba78.c
/* Return 1 when the Hyena AI controller is busy in a non-default state. */
#define OV_SELF_0219BA78
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_HyenaAi_IsBusy(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    if (OV_BOOL_TEST(ai_ctrl->cur_state == ai_ctrl->default_state) != 1)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
