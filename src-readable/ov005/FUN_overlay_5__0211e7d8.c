// FUN_overlay_5__0211e7d8 - readable. matched: src/ov005/FUN_overlay_5__0211e7d8.c
/* Advance main-screen boot logos, handle skip input, and transition to Title or Opening Movie. */
#define OV_SELF_0211E7D8
#include "psz_ov_boot.h"

void BootLogos_UpdateMainTrack(int *state)
{
    int has_save;
    int slot_idx;
    const char *logo_path;

    if (state[8] == 1 && state[2] > g_BootLogos_SkipDelays[state[8]] && OvBoot_IsButtonPressed(9)) {
        if (OvBoot_IsAudioStreamReady())
            BootLogos_AdvanceTrack(state, 0);
        return;
    }
    if (state[10] == 1) {
        if (state[8] >= 3) {
            if (!OvBoot_IsAudioStreamReady())
                return;
            has_save = 0;
            for (slot_idx = 0; slot_idx < 3; slot_idx++) {
                OvBoot_SelectSaveSlot(OvBoot_GetSaveMgr(), slot_idx);
                has_save |= OV_U8_AT(OvBoot_GetActiveSaveSlot(OvBoot_GetSaveMgr()), 100) != 0;
            }
            if (has_save == 1)
                OvBoot_RequestGameState(OvBoot_GetGameStateMgr(), 0, 0);
            else
                OvBoot_RequestGameState(OvBoot_GetGameStateMgr(), 7, 1);
        } else {
            logo_path = g_BootLogos_MainLogoPaths[state[8]];
            if (logo_path)
                OvBoot_LoadBgResource(state, logo_path, 3, 0, 1);
            state[10] = 2;
            OvBoot_StartScreenFade(1, 1, 0);
        }
    } else {
        state[2]++;
        if (OV_U64_AT(state, 16) < OV_U64(OV_S64(state[2])))
            BootLogos_AdvanceTrack(state, 0);
    }
}
