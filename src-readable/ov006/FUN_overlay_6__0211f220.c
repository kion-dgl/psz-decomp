// FUN_overlay_6__0211f220 - readable. matched: src/ov006/FUN_overlay_6__0211f220.c
/* Script command: parse a frame index and seek animation slot 0 on the owner's active actor. */
#include "psz_ov006.h"

void EndingCredits_CmdSetAnimFrame(char *script)
{
    int frame_idx = G10_Atoi(script + 96);
    char *player = OV_PTR_AT(char *, OV_PTR_AT(char *, script, 672), 752);
    void *anim_slot = EntitySlot_Resolve(OV_VPTR_AT(player, 140), 0);

    if (anim_slot)
        EntitySlot_SetCounter(anim_slot, frame_idx);
}
