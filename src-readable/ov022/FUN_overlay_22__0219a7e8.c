// FUN_overlay_22__0219a7e8 - readable. matched: src/ov022/FUN_overlay_22__0219a7e8.c
/* Find the living party player with the lowest current HP stat. */
#define OV_SELF_0219A7E8
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_FindLowestHpPlayer(void) {
    int chosen = -1;
    unsigned short best = 0xffff;
    for (int pass = 0; pass < 2 && chosen == -1; pass++) {
        for (int index = 0; index < 4; index++) {
            BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(index, 1));
            if (player) {
                if (pass == 1 || !player->IsType3()) {
                    BossMechPlayerStats st = *(BossMechPlayerStats *)(OV_OFF_PTR(player, 0x14e));
                    if (best > st.s[0]) {
                        chosen = index;
                        best = st.s[0];
                    }
                }
            }
        }
    }
    return chosen;
}

#ifdef __cplusplus
}
#endif
