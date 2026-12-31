// FUN_overlay_23__021999f0 - readable. matched: src/ov023/FUN_overlay_23__021999f0.c
/* Delete the Booma idle AI state object. */
#define OV_SELF_021999F0
#include "psz_ov023.h"

char *EnemyTower_BoomaIdleDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
