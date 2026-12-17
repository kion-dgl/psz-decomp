// FUN_overlay_19__0219ac10 - readable. matched: src/ov019/FUN_overlay_19__0219ac10.c
/* Construct Dark Falz's idle/taunt AI state handler. */
#define OV_SELF_0219AC10
#include "psz_ov019.h"

void *BossDarkFalz_IdleStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_IdleStateVtable);
    state[3] = 0;
    return state;
}
