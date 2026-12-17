// FUN_overlay_24__0219bf44 - readable. matched: src/ov024/FUN_overlay_24__0219bf44.c
/* Delete the Hyena bark AI state object. */
#define OV_SELF_0219BF44
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaBarkState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
