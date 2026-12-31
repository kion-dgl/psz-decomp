// FUN_overlay_29__021985b8 - readable. matched: src/ov029/FUN_overlay_29__021985b8.c
/* Deleting destructor for the Finjer orbit AI state. */
#define OV_SELF_021985B8
#include "psz_ov029.h"

char *EnemyArca_FinjerOrbitDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
