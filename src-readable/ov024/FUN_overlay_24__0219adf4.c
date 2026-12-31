// FUN_overlay_24__0219adf4 - readable. matched: src/ov024/FUN_overlay_24__0219adf4.c
/* Queue the Vulture flinch state on damage via Thumb tail call. */
#define OV_SELF_0219ADF4
#include "psz_ov024.h"

void EnemyGurhacia_VultureAi_OnDamage(EnemyGurhaciaVultureAi *ai_ctrl)
{
    OV024_CALL_QUEUE_NEXT_STATE(ai_ctrl, ai_ctrl->state_flinch);
}
