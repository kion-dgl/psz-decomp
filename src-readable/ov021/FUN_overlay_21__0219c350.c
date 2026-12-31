// FUN_overlay_21__0219c350 - readable. matched: src/ov021/FUN_overlay_21__0219c350.c
/* Run base tentacle state cleanup and free Tentacle State 05 (Thrust). */
#define OV_SELF_0219C350
#include "psz_ov021.h"

char *BossOctoDiablo_TentState05ThrustDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
