// FUN_overlay_5__0211e938 - readable. matched: src/ov005/FUN_overlay_5__0211e938.c
/* Step a boot-logo track to its next page, reload its duration, and start the fade-out. */
#define OV_SELF_0211E938
#include "psz_ov_boot.h"

void BootLogos_AdvanceTrack(BootLogosState *logos, int track_idx)
{
    logos->page_index[track_idx]++;
    logos->elapsed[track_idx] = 0;
    logos->duration[track_idx] = g_BootLogos_Durations[track_idx][logos->page_index[track_idx]];
    logos->page_state[track_idx] = 1;
    OvBoot_StartScreenFade(track_idx == 0 ? 1 : 2, 2, 0);
}
