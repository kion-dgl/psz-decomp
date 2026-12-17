// FUN_overlay_22__021986f8 - readable. matched: src/ov022/FUN_overlay_22__021986f8.c
/* Apply a floor-grid hazard status event to live players standing inside the given cell. */
#define OV_SELF_021986F8
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_CoreHitPlayersInCell(char *self, int cell, unsigned operation) {
    if (cell >= 0 && cell < 9) {
        BossMechGridSlot *slot = (BossMechGridSlot *)(self + 92 + cell * 24);
        unsigned bit = 1;
        for (int i = 0; i < 4; i++, bit <<= 1) {
            if ((slot->mask & bit) == 0) {
                BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(i, 1));
                if (player && ((player->v16() == 2) ? 1 : 0) == 0) {
                    int cur = BossMech_CoreWorldToGridCell(player->x, player->z); if (cur == cell) {
                        BossMech_SubSendPlayerEvent(self, operation, i);
                        slot->mask |= bit;
                    }
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
