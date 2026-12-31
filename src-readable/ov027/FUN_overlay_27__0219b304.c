// FUN_overlay_27__0219b304 - readable. matched: src/ov027/FUN_overlay_27__0219b304.c
/* Deleting destructor for the Bat hover-strafe AI state. */
#define OV_SELF_0219B304
#include "psz_ov027.h"

char *EnemyMakara_BatHoverDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
