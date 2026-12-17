// FUN_overlay_27__0219a1fc - readable. matched: src/ov027/FUN_overlay_27__0219a1fc.c
/* Return the Mole burrow-spawn state as its initial AI state. */
#define OV_SELF_0219A1FC
#include "psz_ov027.h"

void *EnemyMakara_MoleAiGetInitialState(EnemyMakaraMoleAi *ai)
{
    return ai->state_burrow;
}
