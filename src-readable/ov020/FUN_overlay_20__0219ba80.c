// FUN_overlay_20__0219ba80 - readable. matched: src/ov020/FUN_overlay_20__0219ba80.c
/* Fly across the sky orbit trajectory until reaching the exit altitude or target zone. */
#define OV_SELF_0219BA80
#include "psz_ov020.h"

void BossReyburn_SkyOrbitUpdate(void *self) {
    enum { E0 = 0, E1 = 1 };
    void *actor = OV_VPTR_AT(self, 4), *owner = OV_VPTR_AT(self, 8);
    BossReyburnVec3 position = *(BossReyburnVec3 *)(OV_CPTR(actor) + 56), target, velocity;
    int cosine, vertical, horizontal, dx, delta, scaled, absolute, adx, apx, px, vx, vy;
    unsigned short angle;

    if OV020_ENUM_RAW(position.y < g_BossReyburn_SkyOrbitParams[3]) {
        angle = (unsigned short)((int)((unsigned)((Model_GetAnimFrame(G9Actor_GetModelSlot(actor, 0), 0) >> 12) - 22) << 15) / 30);
        cosine = g_BossReyburn_SinCosTable[(angle >> 4) * 2 + 1];
        Fx32_AbsToDst(&absolute, &cosine);
        Fx32_MulToDst(&scaled, &g_BossReyburn_SkyOrbitVertGainFx, &absolute);
        vertical = g_BossReyburn_SkyOrbitParams[5] + scaled;
        horizontal = 0;
        if (G10_ActorGetWorldPos(OV_S32_AT(self, 0x10), &target)) {
            if (!(g_BossReyburn_SkyOrbitInitGuards[2] & 1)) { g_BossReyburn_SkyOrbitParams[2] = 0x1000; g_BossReyburn_SkyOrbitInitGuards[2] |= 1; }
            if (!(g_BossReyburn_SkyOrbitInitGuards[1] & 1)) { g_BossReyburn_SkyOrbitParams[6] = 0x5000; g_BossReyburn_SkyOrbitInitGuards[1] |= 1; }
            if (!(g_BossReyburn_SkyOrbitInitGuards[0] & 1)) { g_BossReyburn_SkyOrbitParams[1] = 0x19a; g_BossReyburn_SkyOrbitInitGuards[0] |= 1; }
            int posx = OV020_VOL_S32(position.x); dx = target.x - posx;
            Fx32_AbsToDst(&adx, &dx);
            if OV020_ENUM_RAW(adx > g_BossReyburn_SkyOrbitParams[2]) {
                px = posx;
                Fx32_AbsToDst(&apx, &px);
                if OV020_ENUM_RAW(apx < g_BossReyburn_SkyOrbitParams[6]) {
                    if OV020_ENUM_RAW(dx > g_BossReyburn_ZeroFx)
                        horizontal = g_BossReyburn_SkyOrbitParams[1];
                    else
                        horizontal = -g_BossReyburn_SkyOrbitParams[1];
                }
            }
        }
        delta = G8EnemyActor_GetSpeed(actor);
        Fx32_MulToDst(&vy, &delta, &vertical);
        Fx32_MulToDst(&vx, &delta, &horizontal);
        velocity.x = vx;
        velocity.y = vy;
        velocity.z = g_BossReyburn_ZeroFx;
        BossReyburn_FlightSetVelocity(actor, &velocity);
    } else {
        BossReyburn_FlightSetAutoRoll(actor, 0);
        StageStateMachine_QueueDefault(OV_VPTR_AT(self, 8));
    }
    if (--OV_S32_AT(self, 0xc) <= 0)
        OV_S32_AT(owner, 0x90) = 0;
}
