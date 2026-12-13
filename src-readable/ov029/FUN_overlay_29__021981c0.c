// FUN_overlay_29__021981c0 - readable. matched: src/ov029/FUN_overlay_29__021981c0.c
/* Deleting destructor for the Finjer charge AI state. */
#define OV_SELF_021981C0
#include "psz_ov029.h"

char *EnemyArca_FinjerChargeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
