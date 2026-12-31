// FUN_overlay_23__0219956c - readable. matched: src/ov023/FUN_overlay_23__0219956c.c
/* Delete the Booma claw-swipe AI state object. */
#define OV_SELF_0219956C
#include "psz_ov023.h"

char *EnemyTower_BoomaSwipeDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
