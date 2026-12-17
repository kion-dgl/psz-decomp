// FUN_overlay_27__0219b580 - readable. matched: src/ov027/FUN_overlay_27__0219b580.c
/* Deleting destructor for the Tiger strafe AI state. */
#define OV_SELF_0219B580
#include "psz_ov027.h"

char *EnemyMakara_TigerStrafeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
