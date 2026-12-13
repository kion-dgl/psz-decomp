// FUN_overlay_21__0219d494 - readable. matched: src/ov021/FUN_overlay_21__0219d494.c
/* Run base tentacle state cleanup and free Tentacle State 11 (Defeat). */
#define OV_SELF_0219D494
#include "psz_ov021.h"

char *BossOctoDiablo_TentState11DefeatDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
