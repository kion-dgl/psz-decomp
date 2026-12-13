// FUN_overlay_11__0211ffe4 - readable. matched: src/ov011/FUN_overlay_11__0211ffe4.c
/* Select an animation clip by index, reset playback counters, and copy its base GX quad commands. */
#define OV_SELF_0211FFE4
#include "psz_ov011.h"

void CharCreate_AnimSetClip(char *player, int clip_idx)
{
    if (clip_idx >= 0) {
        OV_S32_AT(player, 11172) = 1;
        OV_S32_AT(player, 916) = 0;
        OV_S32_AT(player, 11168) = 0;
        OV_S32_AT(player, 920) = 0;
        OV_S32_AT(player, 912) = clip_idx;
        OV_VPTR_AT(player, 908) = OV_PTR_AT(CharCreateAnimArchive *, player, 904)->clips[OV_S32_AT(player, 912)];
        CharCreate_AnimCopyClipCmds(player, OV_OFF_PTR(player, 928), OV_VPTR_AT(player, 908));
    }
}
