// FUN_overlay_27__0219be28 - readable. matched: src/ov027/FUN_overlay_27__0219be28.c
/* Deleting destructor for the Tiger flinch AI state. */
#define OV_SELF_0219BE28
#include "psz_ov027.h"

char *EnemyMakara_TigerFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
