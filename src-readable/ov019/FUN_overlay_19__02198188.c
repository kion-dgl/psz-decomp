// FUN_overlay_19__02198188 - readable. matched: src/ov019/FUN_overlay_19__02198188.c
/* Ramp Dark Falz turning acceleration up or down, clear the turning flag, and update all sub-objects. */
#define OV_SELF_02198188
#include "psz_ov019.h"

void BossDarkFalz_UpdateTurnAndSubObjs(int *actor_words)
{
    if (actor_words[103] == 1) {
        int next_accel;
        actor_words[102] += 128;
        next_accel = actor_words[102];
        if (next_accel >= DF_FX_ONE)
            next_accel = DF_FX_ONE;
        actor_words[102] = next_accel;
    } else {
        int next_accel;
        actor_words[102] -= 128;
        next_accel = actor_words[102];
        if (next_accel <= 0)
            next_accel = 0;
        actor_words[102] = next_accel;
    }
    actor_words[103] = 0;
    BossDarkFalz_UpdateSubObjs(actor_words);
}
