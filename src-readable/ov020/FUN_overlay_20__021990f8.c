// FUN_overlay_20__021990f8 - readable. matched: src/ov020/FUN_overlay_20__021990f8.c
/* Construct the BossReyburn AI host, all 20 state objects, and 16 action sequences. */
#define OV_SELF_021990F8
#include "psz_ov020.h"

void *BossReyburn_AiHostCtor(void *self) {
    void *child;
    int i, j;

    StageStateHost_CtorA(self);
    OV_VPTR_AT(self, 0) = g_BossReyburn_AiHostVtable;
    OV_S32_AT(self, 0x90) = 0;
    OV_S32_AT(self, 0x94) = 0;
    OV_S32_AT(self, 0x98) = 0;
    OV_S32_AT(self, 0x9c) = 0;
    OV_S32_AT(self, 0xa0) = 0;
    OV_S32_AT(self, 0xa8) = 0;
    OV_S32_AT(self, 0xac) = 0;
    OV_S32_AT(self, 0xb0) = g_BossReyburn_AiTimerParams[0];
    OV_S32_AT(self, 0xb4) = g_BossReyburn_AiTimerParams[1];
    OV_S32_AT(self, 0xb8) = 0;
    OV_S32_AT(self, 0xbc) = g_BossReyburn_AiTimerParams[2];
    OV_S32_AT(self, 0xc0) = -1;
    OV_S32_AT(self, 0xc4) = 0;
    OV_S32_AT(self, 0xc8) = 1;
    OV_S32_AT(self, 0xcc) = 0;
    OV_S32_AT(self, 0xd0) = 0;
    OV_S32_AT(self, 0xd4) = 0;
    OV_S32_AT(self, 0xd8) = 0;
    OV_S32_AT(self, 0xdc) = 0;
    OV_S32_AT(self, 0xe0) = 0;
    OV_S32_AT(self, 0xe4) = 0;
    OV_S32_AT(self, 0xe8) = 0;
    OV_S32_AT(self, 0xec) = 0;
    OV_S32_AT(self, 0xf0) = 0;
    OV_S32_AT(self, 0xf4) = 0;
    OV_S32_AT(self, 0xf8) = 0;
    OV_S32_AT(self, 0xfc) = 0;
    OV_S32_AT(self, 0x100) = 0;
    OV_S32_AT(self, 0x104) = 0;
    OV_S32_AT(self, 0x108) = 0;
    OV_S32_AT(self, 0x10c) = 0;
    OV_S32_AT(self, 0x110) = 0;
    OV_S32_AT(self, 0x114) = 0;
    OV_S32_AT(self, 0x118) = 0;
    OV_S32_AT(self, 0x11c) = 0;
    OV_S32_AT(self, 0x120) = 0;
    BossReyburn_CommandClear(OV_CPTR(self) + 48);
    BossReyburn_CommandClear(OV_CPTR(self) + 96);
    OV_S8_AT(self, 0x60) |= 1;
    OV_S8_AT(self, 0x61) = 0;
    OV_S8_AT(self, 0x60) |= 2;
    OV_S8_AT(self, 0x60) |= 4;
    child = psz_new(12); if (child) child = BossReyburn_IntroFlyStateCtor(child); OV_VPTR_AT(self, 0xcc) = child;
    child = psz_new(12); if (child) child = BossReyburn_StandIdleStateCtor(child); OV_VPTR_AT(self, 0xd0) = child;
    child = psz_new(12); if (child) child = BossReyburn_StaggerStateCtor(child); OV_VPTR_AT(self, 0xd4) = child;
    child = psz_new(40); if (child) child = BossReyburn_DeathStateCtor(child); OV_VPTR_AT(self, 0xd8) = child;
    child = psz_new(44); if (child) child = BossReyburn_TakeoffStateCtor(child); OV_VPTR_AT(self, 0xdc) = child;
    child = psz_new(20); if (child) child = BossReyburn_SkyOrbitStateCtor(child); OV_VPTR_AT(self, 0xe0) = child;
    child = psz_new(36); if (child) child = BossReyburn_LandingStateCtor(child); OV_VPTR_AT(self, 0xe4) = child;
    child = psz_new(64); if (child) child = BossReyburn_SwoopDiveStateCtor(child); OV_VPTR_AT(self, 0xe8) = child;
    child = psz_new(76); if (child) child = BossReyburn_AerialFlybyStateCtor(child); OV_VPTR_AT(self, 0xec) = child;
    child = psz_new(40); if (child) child = BossReyburn_FireBreathStateCtor(child); OV_VPTR_AT(self, 0xf0) = child;
    child = psz_new(52); if (child) child = BossReyburn_SweepBreathStateCtor(child); OV_VPTR_AT(self, 0xf4) = child;
    child = psz_new(28); if (child) child = BossReyburn_RushChargeStateCtor(child); OV_VPTR_AT(self, 0xf8) = child;
    child = psz_new(12); if (child) child = BossReyburn_RoarStateCtor(child); OV_VPTR_AT(self, 0xfc) = child;
    child = psz_new(36); if (child) child = BossReyburn_StompBiteStateCtor(child); OV_VPTR_AT(self, 0x100) = child;
    child = psz_new(16); if (child) child = BossReyburn_WalkStalkStateCtor(child); OV_VPTR_AT(self, 0x104) = child;
    child = psz_new(32); if (child) child = BossReyburn_AerialBarrageStateCtor(child); OV_VPTR_AT(self, 0x108) = child;
    child = psz_new(28); if (child) child = BossReyburn_TurnToTargetStateCtor(child); OV_VPTR_AT(self, 0x10c) = child;
    child = psz_new(12); if (child) child = BossReyburn_FlinchStateCtor(child); OV_VPTR_AT(self, 0x110) = child;
    child = psz_new(68); if (child) child = BossReyburn_LeapSlamStateCtor(child); OV_VPTR_AT(self, 0x114) = child;
    child = psz_new(20); if (child) child = BossReyburn_TailWhipStateCtor(child); OV_VPTR_AT(self, 0x118) = child;
    {
        void *a0[] = { OV_VPTR_AT(self, 0xcc), OV_VPTR_AT(self, 0xe4), OV_VPTR_AT(self, 0xfc) };
        void *a1[] = { OV_VPTR_AT(self, 0x110) };
        void *a2[] = { OV_VPTR_AT(self, 0xfc), OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0x100) };
        void *a3[] = { OV_VPTR_AT(self, 0xfc) };
        void *a4[] = { OV_VPTR_AT(self, 0x118) };
        void *a5[] = { OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0xf4) };
        void *a6[] = { OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0xf0) };
        void *a7[] = { OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0xf8) };
        void *a8[] = { OV_VPTR_AT(self, 0x114) };
        void *a9[] = { OV_VPTR_AT(self, 0xdc), OV_VPTR_AT(self, 0xe0), OV_VPTR_AT(self, 0xe8) };
        void *a10[] = { OV_VPTR_AT(self, 0xdc), OV_VPTR_AT(self, 0xe0), OV_VPTR_AT(self, 0xec), OV_VPTR_AT(self, 0xe4) };
        void *a11[] = { OV_VPTR_AT(self, 0xdc), OV_VPTR_AT(self, 0xe0), OV_VPTR_AT(self, 0x108), OV_VPTR_AT(self, 0xe4) };
        void *a12[] = { OV_VPTR_AT(self, 0xd4) };
        void *a13[] = { OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0xf8), OV_VPTR_AT(self, 0xf0) };
        void *a14[] = { OV_VPTR_AT(self, 0x114), OV_VPTR_AT(self, 0xf0) };
        void *a15[] = { OV_VPTR_AT(self, 0x10c), OV_VPTR_AT(self, 0xf0), OV_VPTR_AT(self, 0xf0) };
        BossReyburnSequence table[] = {
            { a0, 3 }, { a1, 1 }, { a2, 3 }, { a3, 1 },
            { a4, 1 }, { a5, 2 }, { a6, 2 }, { a7, 2 },
            { a8, 1 }, { a9, 3 }, { a10, 4 }, { a11, 4 },
            { a12, 1 }, { a13, 3 }, { a14, 2 }, { a15, 3 }
        };
        OV_VPTR_AT(self, 0x11c) = psz_new_array(128);
        OV_S32_AT(self, 0x120) = 16;
        for (i = 0; i < 16; i++) {
            BossReyburnSequence *src = &table[i];
            BossReyburnSequence *arr = (BossReyburnSequence *)OV_VPTR_AT(self, 0x11c);
            BossReyburnSequence *dst = &arr[i];
            int count = (dst->count = src->count);
            arr[i].items = psz_new_array(count * 4);
            for (j = 0; j < count; j++)
                dst->items[j] = src->items[j];
        }
    }
    OV_S32_AT(self, 0x124) = -1;
    OV_S32_AT(self, 0x128) = -1;
    return self;
}
