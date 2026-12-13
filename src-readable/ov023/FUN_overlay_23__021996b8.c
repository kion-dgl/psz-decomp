// FUN_overlay_23__021996b8 - readable. matched: src/ov023/FUN_overlay_23__021996b8.c
/* Delete the Booma wander AI state object. */
#define OV_SELF_021996B8
#include "psz_ov023.h"

char *EnemyTower_BoomaWanderDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
