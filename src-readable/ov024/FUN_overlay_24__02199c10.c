// FUN_overlay_24__02199c10 - readable. matched: src/ov024/FUN_overlay_24__02199c10.c
/* Delete the Lion walk AI state object. */
#define OV_SELF_02199C10
#include "psz_ov024.h"

void *EnemyGurhacia_LionWalkState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
