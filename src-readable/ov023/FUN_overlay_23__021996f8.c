// FUN_overlay_23__021996f8 - readable. matched: src/ov023/FUN_overlay_23__021996f8.c
/* Delete the Booma flinch AI state object. */
#define OV_SELF_021996F8
#include "psz_ov023.h"

char *EnemyTower_BoomaFlinchDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
