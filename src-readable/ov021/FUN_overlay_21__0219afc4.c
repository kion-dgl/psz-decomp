// FUN_overlay_21__0219afc4 - readable. matched: src/ov021/FUN_overlay_21__0219afc4.c
/* Configure one of two three-step tentacle motion patterns and its tuning mode. */
#define OV_SELF_0219AFC4
#include "psz_ov021.h"

void BossOctoDiablo_TentacleApplyPattern(int *tentacle, int mode)
{
    if (mode == 0) {
        tentacle[4] = 0;
        tentacle[10] = tentacle[2] + 1;
        tentacle[11] = tentacle[2] + 3;
        tentacle[12] = tentacle[2] + 7;
        BossOctoDiablo_TentacleSetTuningMode(tentacle, 0);
    } else if (mode == 1) {
        tentacle[4] = 1;
        tentacle[10] = tentacle[2] + 5;
        tentacle[11] = tentacle[2] + 11;
        tentacle[12] = tentacle[2] + 13;
        BossOctoDiablo_TentacleSetTuningMode(tentacle, 1);
    }
}
