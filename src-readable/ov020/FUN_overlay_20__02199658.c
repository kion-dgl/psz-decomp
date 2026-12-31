// FUN_overlay_20__02199658 - readable. matched: src/ov020/FUN_overlay_20__02199658.c
/* Construct the ground fireball-breath AI state and install its vtable. */
#define OV_SELF_02199658
#include "psz_ov020.h"

void *BossReyburn_FireBreathStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_FireBreathVtable);
    return state_obj;
}
