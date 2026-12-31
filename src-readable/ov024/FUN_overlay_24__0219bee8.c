// FUN_overlay_24__0219bee8 - readable. matched: src/ov024/FUN_overlay_24__0219bee8.c
/* Delete the Hyena death AI state object. */
#define OV_SELF_0219BEE8
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaDeathState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
