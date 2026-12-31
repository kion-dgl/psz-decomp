// FUN_overlay_23__021993d0 - readable. matched: src/ov023/FUN_overlay_23__021993d0.c
/* Delete the Booma spawn AI state object. */
#define OV_SELF_021993D0
#include "psz_ov023.h"

char *EnemyTower_BoomaSpawnDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
