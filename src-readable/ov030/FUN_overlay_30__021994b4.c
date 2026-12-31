// FUN_overlay_30__021994b4 - readable. matched: src/ov030/FUN_overlay_30__021994b4.c
/* Deleting destructor for the Eulad spawn AI state. */
#define OV_SELF_021994B4
#include "psz_ov030.h"

char *EnemyShrine_EuladSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
