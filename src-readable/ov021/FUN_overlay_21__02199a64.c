// FUN_overlay_21__02199a64 - readable. matched: src/ov021/FUN_overlay_21__02199a64.c
/* Initialize the base Boss AI state vtable and clear its owner and host links. */
#define OV_SELF_02199A64
#include "psz_ov021.h"

void *BossOctoDiablo_StateBaseCtor(unsigned int *state)
{
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_StageContext);
    state[1] = 0;
    state[2] = 0;
    return state;
}
