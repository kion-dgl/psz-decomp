// FUN_overlay_31__0219acfc - readable. matched: src/ov031/FUN_overlay_31__0219acfc.c
/* Deleting destructor for the Mother Core swipe AI state. */
#define OV_SELF_0219ACFC
#include "psz_ov031.h"

char *BossMother_CoreSwipeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
