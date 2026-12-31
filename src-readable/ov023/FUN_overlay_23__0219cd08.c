// FUN_overlay_23__0219cd08 - readable. matched: src/ov023/FUN_overlay_23__0219cd08.c
/* Delete the Mother triple-slash AI state object. */
#define OV_SELF_0219CD08
#include "psz_ov023.h"

char *EnemyTower_MotherSlashDelDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
