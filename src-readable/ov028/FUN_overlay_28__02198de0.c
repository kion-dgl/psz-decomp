// FUN_overlay_28__02198de0 - readable. matched: src/ov028/FUN_overlay_28__02198de0.c
/* Delete the Pobomma idle AI state. */
#define OV_SELF_02198DE0
#include "psz_ov028.h"

void *EnemyParu_PobommaIdleDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
