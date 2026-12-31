// FUN_overlay_24__021986b4 - readable. matched: src/ov024/FUN_overlay_24__021986b4.c
/* Delete the Snake flinch AI state object. */
#define OV_SELF_021986B4
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeFlinchState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
