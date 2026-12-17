// FUN_overlay_26__0219a428 - readable. matched: src/ov026/FUN_overlay_26__0219a428.c
/* Deleting destructor for the Stagg circle AI state. */
#define OV_SELF_0219A428
#include "psz_ov026.h"

void *EnemyRioh_StaggCircleDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
