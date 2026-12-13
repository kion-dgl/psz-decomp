// FUN_overlay_20__0219a874 - readable. matched: src/ov020/FUN_overlay_20__0219a874.c
/* Configure the mirrored intro flight spline, start fly animation, and enable part hitboxes. */
#define OV_SELF_0219A874
#include "psz_ov020.h"

void BossReyburn_IntroFlyEnter(char *self) {
    char *owner = *OV_PTR(char **, (self + 4));

    *OV_PTR(unsigned int *, (owner + 236)) |= 0x10;
    BossReyburn_FlightSetAutoPitch(owner, 1);
    BossReyburn_FlightSetAutoRoll(owner, 1);
    BossReyburn_SetAirborneFlag(owner, 1);
    BossReyburn_FlightSetAutoYaw(owner, 1);
    BossReyburn_FlightSetRollLimit(owner, 0x2800);
    BossReyburn_FlightSetPitchLimit(owner, 0xa000);

    if (!(g_BossReyburn_IntroInitGuard & 1)) {
        g_BossReyburn_IntroPt0.x = 0x1e000;
        g_BossReyburn_IntroPt0.y = 0xa000;
        g_BossReyburn_IntroPt0.z = 0;

        g_BossReyburn_IntroPt1.x = 0x1e000;
        g_BossReyburn_IntroPt1.y = 0xa000;
        g_BossReyburn_IntroPt1.z = -0x14000;

        g_BossReyburn_IntroPt2.x = 0x14000;
        g_BossReyburn_IntroPt2.y = 0xa000;
        g_BossReyburn_IntroPt2.z = -0x28000;

        g_BossReyburn_IntroPt3.x = 0xa000;
        g_BossReyburn_IntroPt3.y = 0xa000;
        g_BossReyburn_IntroPt3.z = -0x28000;

        g_BossReyburn_IntroPt4.x = 0;
        g_BossReyburn_IntroPt4.y = 0xa000;
        g_BossReyburn_IntroPt4.z = -0x14000;

        g_BossReyburn_IntroPt5.x = 0;
        g_BossReyburn_IntroPt5.y = 0xa000;
        g_BossReyburn_IntroPt5.z = -0xa000;

        g_BossReyburn_IntroInitGuard |= 1;
    }

    *(BossReyburnVec3 *)(owner + 56) = g_BossReyburn_IntroPt0;
    *OV_PTR(unsigned short *, (owner + 68)) = 0x8000;
    BossReyburn_FlightSetSplinePath(owner, &g_BossReyburn_IntroPt0, 6);
    BossReyburn_FlightSetSpeedImmediate(owner, 0x800);
    BossReyburn_FlightSetAccel(owner, 0xcd);
    StageEvent_StartTrack(owner, 0, 0x12, 0x1000, 0);

    {
        BossReyburnFxVal *src = (BossReyburnFxVal *)&g_BossReyburn_IntroPt5;
        BossReyburnIntroSubFx *sub = (BossReyburnIntroSubFx *)(*OV_PTR(char **, (self + 8)) + 48);
        sub->x = src[0];
        sub->z = src[2];
    }

    G9EnemyPart_SetHitFlag(owner, 0, 0);
    G9EnemyPart_SetHitFlag(owner, 1, 0);
    G9EnemyPart_SetHitFlag(owner, 2, 0);
    G9EnemyPart_SetHitFlag(owner, 3, 0);

    *OV_PTR(unsigned int *, (owner + 236)) &= ~0x100u;
}
