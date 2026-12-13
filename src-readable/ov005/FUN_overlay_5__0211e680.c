// FUN_overlay_5__0211e680 - readable. matched: src/ov005/FUN_overlay_5__0211e680.c
/* Construct the boot-logos controller's two background holders and zero both screen track states. */
#define OV_SELF_0211E680
#include "psz_ov_boot.h"

void *BootLogos_Ctor(int *state)
{
    int idx;

    OvBoot_ConstructArray(state, 2, 4,
                          OV_PTR(OvBootCtorFn, OV_UINT(g_OvBoot_BgHolderCtorThumb) + 0u),
                          OV_PTR(OvBootCtorFn, OV_UINT(g_OvBoot_BgHolderDtorThumb) + 0u));
    OvBoot_MemZero(state + 2, 8);
    OvBoot_MemZero(state + 4, 16);
    OvBoot_MemZero(state + 8, 8);
    OvBoot_MemZero(state + 10, 8);
    for (idx = 0; idx < 2; idx++) {
        state[4 + 2 * idx] = 0;
        state[5 + 2 * idx] = 0;
        state[8 + idx] = 0;
        state[2 + idx] = 0;
        state[10 + idx] = 0;
    }
    return state;
}
