// FUN_overlay_20__021995a8 - readable. matched: src/ov020/FUN_overlay_20__021995a8.c
/* Initialize the base BossReyburn AI state object vtable and owner links. */
#define OV_SELF_021995A8
#include "psz_ov020.h"

void *BossReyburn_AiStateBaseCtor(unsigned int *state_obj)
{
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_AiStateBaseVtable);
    state_obj[1] = 0;
    state_obj[2] = 0;
    return state_obj;
}
