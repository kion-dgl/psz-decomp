// FUN_overlay_19__0219c280 - readable. matched: src/ov019/FUN_overlay_19__0219c280.c
/* Enter the altitude-shift state: pick ascend (anim 6) or descend (anim 7) and vertical step speed from AI airborne flag. */
#define OV_SELF_0219C280
#include "psz_ov019.h"

void BossDarkFalz_AltShiftStateEnter(unsigned int *state)
{
    unsigned int *ai_ctrl = OV_PTR(unsigned int *, state[2]);
    void *actor = OV_VPTR(state[1]);
    int anim_id = 7;

    state[3] = g_BossDarkFalz_AltBounds[1];
    state[4] = ai_ctrl[36];
    if (state[4] == 1) {
        state[3] = *g_BossDarkFalz_AltBounds;
        anim_id = 6;
    }
    StageEvent_StartTrack(actor, 0, anim_id, DF_FX_ONE, 0);
}
