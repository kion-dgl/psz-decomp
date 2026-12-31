// FUN_overlay_26__0219adb0 - readable. matched: src/ov026/FUN_overlay_26__0219adb0.c
/* Deleting destructor for the Stagg evade AI state. */
#define OV_SELF_0219ADB0
#include "psz_ov026.h"

void *EnemyRioh_StaggEvadeDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
