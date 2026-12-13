// FUN_overlay_21__0219f8d0 - readable. matched: src/ov021/FUN_overlay_21__0219f8d0.c
/* Position the captured player and start the Grab Throw A animation track. */
#define OV_SELF_0219F8D0
#include "psz_ov021.h"

void BossOctoDiablo_State10GrabThrowAEnter(int *state)
{
    int *ai_data = OV_PTR(int *, state[2]);
    int *player;

    StageEvent_StartTrack(OV_VPTR(state[1]), 0, 20, 4096, 0);
    state[7] = ai_data[42];
    OV021_VEC_AT(state, 16) = OV021_VEC_AT(ai_data, 172);
    player = OV_PTR(int *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, state[7])));
    if (player) {
        player[62] &= ~2;
        PlayerActor_TeleportVec(player, state + 4);
    }
    state[3] = 0;
    state[8] = 0;
}
