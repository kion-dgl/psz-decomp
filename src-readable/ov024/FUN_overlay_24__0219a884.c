// FUN_overlay_24__0219a884 - readable. matched: src/ov024/FUN_overlay_24__0219a884.c
/* Return 1 when the Lizard AI controller is currently in its default idle state. */
#define OV_SELF_0219A884
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyGurhacia_LizardAi_IsAtDefaultState(EnemyGurhaciaLizardAi *ai_ctrl)
{
    int at_default = OV_BOOL_TEST(ai_ctrl->cur_state == ai_ctrl->default_state);
    if (at_default == 1)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
