// FUN_overlay_19__0219b940 - readable. matched: src/ov019/FUN_overlay_19__0219b940.c
/* Deleting destructor for Dark Falz's spawn intro AI state. */
#define OV_SELF_0219B940
#include "psz_ov019.h"

char *BossDarkFalz_SpawnStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
