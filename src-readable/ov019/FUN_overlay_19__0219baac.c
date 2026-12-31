// FUN_overlay_19__0219baac - readable. matched: src/ov019/FUN_overlay_19__0219baac.c
/* Enter the crystal-laser state: lock onto the crystal nearest Dark Falz's facing yaw and start turn animation 2. */
#define OV_SELF_0219BAAC
#include "psz_ov019.h"

void BossDarkFalz_CrystalLaserEnter(int *state)
{
    char *actor = OV_CPTR(state[1]);
    int *crystal;

    state[4] = 0;
    crystal = OV_PTR(int *, BossDarkFalz_FindNearestCrystalToYaw(actor, OV_U16_AT(actor, 0x44)));
    if (crystal)
        state[4] = crystal[10];
    state[3] = 0;
    StageEvent_StartTrack(actor, 0, 2, DF_FX_ONE, 0);
}
