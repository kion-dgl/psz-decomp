// FUN_overlay_22__0219cc78 - readable. matched: src/ov022/FUN_overlay_22__0219cc78.c
/* Track nearby players each second and decrement per-player ring hit cooldowns. */
#define OV_SELF_0219CC78
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ChaosSampleTargets(char *self)
{
    int sample = 0;
    int index;

    if (*(int *)(self + 112) >= 60) {
        sample = 1;
        *(int *)(self + 112) = 0;
    }
    *OV_PTR(unsigned *, (self + 112)) += 1;
    for (index = 0; index < 4; index++) {
        signed char *record = OV_PTR(signed char *, (self + 94 + 4 * index));
        BossMechPlayer *player = OV_PTR(BossMechPlayer *, BossMech_FindActivePlayer(index, 1));
        if (player) {
            if (sample == 1) {
                BossMechVec3 position = BOSSMECH_VEC3_AT(player, 0xb4);
                signed char x = (signed char)((int)((unsigned)position.x + 2048) / 4096);
                signed char z = (signed char)((int)((unsigned)position.z + 2048) / 4096);
                enum { BOSSMECH_E0 = 0, BOSSMECH_E1 = 1 };
                if (((player->v16() == 3) ? BOSSMECH_E1 : BOSSMECH_E0) == 0 && record[1] == x && record[2] == z)
                    record[0] = 1;
                else
                    record[0] = 0;
                record[1] = x;
                record[2] = z;
            }
        } else
            BossMech_ChaosZero4(record);
    }
}

#ifdef __cplusplus
}
#endif
