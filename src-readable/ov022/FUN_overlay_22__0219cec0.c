// FUN_overlay_22__0219cec0 - readable. matched: src/ov022/FUN_overlay_22__0219cec0.c
/* Apply ring-hazard damage events to players within squared radius r2. */
#define OV_SELF_0219CEC0
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ChaosHitPlayersInRing(BossMechChaosRingSelf *self, int x, int z, int r2) {
    int i;
    for (i = 0; i < 4; i++) {
        if (self->cd[i] <= 0) {
            BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(i, 1));
            if (player) {
                if (((player->v16() == 2) ? 1 : 0) == 0 && PlayerActor_HasActionSlot(player) == 0) {
                    long long dz = player->z - z;
                    long long dx = player->x - x;
                    int dx2 = (int)((dx * dx + 2048) >> 12);
                    int dz2 = (int)((dz * dz + 2048) >> 12);
                    if (dx2 + dz2 <= r2) {
                        BossMech_SubSendPlayerEvent(self, 1, i);
                        self->cd[i] = 30;
                    }
                }
            }
        } else
            self->cd[i]--;
    }
}

#ifdef __cplusplus
}
#endif
