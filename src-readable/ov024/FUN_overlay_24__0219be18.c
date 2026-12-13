// FUN_overlay_24__0219be18 - readable. matched: src/ov024/FUN_overlay_24__0219be18.c
/* Delete the Hyena lunge AI state object. */
#define OV_SELF_0219BE18
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaLungeState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
