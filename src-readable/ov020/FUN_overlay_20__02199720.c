// FUN_overlay_20__02199720 - readable. matched: src/ov020/FUN_overlay_20__02199720.c
/* Construct the tail-whip attack AI state and install its vtable. */
#define OV_SELF_02199720
#include "psz_ov020.h"

void *BossReyburn_TailWhipStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_TailWhipVtable);
    return state_obj;
}
