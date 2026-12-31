// FUN_overlay_26__021984e0 - readable. matched: src/ov026/FUN_overlay_26__021984e0.c
/* Compute alternating zigzag yaw offset for Usanny chase hops based on remaining hop count. */
#define OV_SELF_021984E0
#include "psz_ov026.h"

unsigned int EnemyRioh_UsannyChaseTurnOffset(EnemyRiohTimedState *state)
{
    unsigned int remaining = OV_U32(state->timer);
    if (remaining == 1)
        return 0;
    if (remaining & 1)
        return 0x900;
    return 0xf700;
}
