// FUN_overlay_22__0219a6c0 - readable. matched: src/ov022/FUN_overlay_22__0219a6c0.c
/* Pick a random living player, preferring players with an active combat action. */
#define OV_SELF_0219A6C0
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_PickActionablePlayer(void) {
    int candidates[4], count = 0, pass, index;
    for (pass = 0; pass < 2 && count == 0; pass++) {
        for (index = 0; index < 4; index++) {
            BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(index, 1));
            if (player) {
                if (pass != 1)
                    if (((player->v16() == 3) ? 1 : 0)) continue;
                if (PlayerActor_HasActionSlot(player) == 1) {
                    candidates[count] = index;
                    count++;
                }
            }
        }
    }
    if (count) return candidates[FieldRand_Mod(count)];
    return -1;
}

#ifdef __cplusplus
}
#endif
