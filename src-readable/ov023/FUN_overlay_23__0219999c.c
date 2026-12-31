// FUN_overlay_23__0219999c - readable. matched: src/ov023/FUN_overlay_23__0219999c.c
/* Delete the Booma chase AI state object. */
#define OV_SELF_0219999C
#include "psz_ov023.h"

char *EnemyTower_BoomaChaseDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
