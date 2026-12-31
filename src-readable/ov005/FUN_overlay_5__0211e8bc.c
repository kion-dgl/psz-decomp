// FUN_overlay_5__0211e8bc - readable. matched: src/ov005/FUN_overlay_5__0211e8bc.c
/* Advance sub-screen boot logos and transition to the Title Screen after the final logo page. */
#define OV_SELF_0211E8BC
#include "psz_ov_boot.h"

void BootLogos_UpdateSubTrack(int *state)
{
    int elapsed;
    int next_page;
    const void *logo_path;

    if (state[11] == 1) {
        logo_path = g_BootLogos_SubLogoPaths[state[9]];
        if (logo_path) {
            OvBoot_LoadBgResource(state + 1, logo_path, 7, 4, 4);
            state[11] = 2;
            OvBoot_StartScreenFade(2, 1, 0);
        }
    } else {
        elapsed = state[3] + 1;
        state[3] = elapsed;
        if (OV_U64_AT(state, 24) < OV_U64(OV_S64(elapsed))) {
            next_page = state[9] + 1;
            if (next_page >= 3)
                OvBoot_RequestGameState(OvBoot_GetGameStateMgr(), 0, 1);
            else if (g_BootLogos_SubLogoPaths[next_page])
                BootLogos_AdvanceTrack(state, 1);
            else
                OvBoot_StartScreenFade(2, 2, 2);
        }
    }
}
