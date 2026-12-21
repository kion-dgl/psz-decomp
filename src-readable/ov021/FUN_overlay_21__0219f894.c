// FUN_overlay_21__0219f894 - readable. matched: src/ov021/FUN_overlay_21__0219f894.c
/* Restore the saved grab position vector and mode onto the boss owner on Grab Hold exit. */
#define OV_SELF_0219F894
#include "psz_ov021.h"

typedef struct BossOctoGrabOwner {
    unsigned char pad[0xa8];
    unsigned int saved_mode;
    BossOctoUVec3 saved_pos;
} BossOctoGrabOwner;

typedef struct BossOctoGrabHoldState {
    unsigned int vtable;
    unsigned int owner_raw;
    BossOctoGrabOwner *ai_host;
    unsigned int step;
    BossOctoUVec3 hold_pos;
    unsigned int hold_mode;
} BossOctoGrabHoldState;

static inline BossOctoUVec3 BossOcto_GetHoldPos(BossOctoGrabHoldState *state)
{
    return state->hold_pos;
}

void BossOctoDiablo_State09GrabHoldExit(BossOctoGrabHoldState *state)
{
    BossOctoGrabOwner *ai_host = state->ai_host;
    ai_host->saved_mode = state->hold_mode;
    ai_host->saved_pos = BossOcto_GetHoldPos(state);
}
