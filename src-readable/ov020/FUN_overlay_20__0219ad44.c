// FUN_overlay_20__0219ad44 - readable. matched: src/ov020/FUN_overlay_20__0219ad44.c
/* Tick ground death dissolve countdown, then hide model parts and mark boss defeated. */
#define OV_SELF_0219AD44
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_DeathUpdateGround(int *p) {
    if (!(g_BossReyburn_DeathInitGuards[1] & 1)) {
        g_BossReyburn_DeathParams[1] = 0x88;
        g_BossReyburn_DeathInitGuards[1] |= 1;
    }
    if (!(g_BossReyburn_DeathInitGuards[0] & 1)) {
        g_BossReyburn_DeathParams[0] = 0x1400;
        g_BossReyburn_DeathInitGuards[0] |= 1;
    }
    int *c = OV_PTR(int *, p[1]);
    switch (p[8]) {
        case 0:
            if (StageEvent_IsTrackEmpty(c, 0)) {
                p[9] = g_BossReyburn_DeathParams[0];
                p[8] = 1;
            }
            break;
        case 1:
            p[9] -= g_BossReyburn_DeathParams[1];
            if ((p[9] <= g_BossReyburn_ZeroFx ? 1 : 0)) {
                ModelPartList_SetPartVisible(c, 0, 0);
                ModelPartList_SetPartVisible(c, 1, 0);
                StageActor_LockFxBit(c, 1);
                G9EnemyPart_SetHitFlag(c, 0, 0);
                G9EnemyPart_SetHitFlag(c, 1, 0);
                G9EnemyPart_SetHitFlag(c, 2, 0);
                G9EnemyPart_SetHitFlag(c, 3, 0);
                c[59] &= ~0x100;
                p[8] = 2;
                c[37] |= 0x10000;
            }
            break;
        case 2:
            break;
    }
}

#ifdef __cplusplus
}
#endif
