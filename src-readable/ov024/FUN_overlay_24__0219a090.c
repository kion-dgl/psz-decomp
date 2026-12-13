// FUN_overlay_24__0219a090 - readable. matched: src/ov024/FUN_overlay_24__0219a090.c
/* Delete the Lion fireball AI state object. */
#define OV_SELF_0219A090
#include "psz_ov024.h"

void *EnemyGurhacia_LionFireballState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
