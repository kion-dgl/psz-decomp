// FUN_overlay_24__021997d4 - readable. matched: src/ov024/FUN_overlay_24__021997d4.c
/* Convert a fixed-point cooldown duration into Lion AI frames scaled by actor speed. */
#define OV_SELF_021997D4
#include "psz_ov024.h"

void EnemyGurhacia_LionAi_SetCooldown(EnemyGurhaciaLionAi *ai_ctrl, int duration_fx)
{
    int speed = G8EnemyActor_GetSpeed(ai_ctrl->actor);
    ai_ctrl->cooldown_frames = OV024_FX_MUL(duration_fx, speed) >> 12;
}
