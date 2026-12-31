// FUN_overlay_23__02199788 - readable. matched: src/ov023/FUN_overlay_23__02199788.c
/* Delete the Booma death AI state object. */
#define OV_SELF_02199788
#include "psz_ov023.h"

char *EnemyTower_BoomaDeathDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
