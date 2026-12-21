// FUN_overlay_6__0211f1f8 - readable. matched: src/ov006/FUN_overlay_6__0211f1f8.c
/* Script command: parse an animation index and play it on the owner's active actor. */
#include "psz_ov006.h"

void EndingCredits_CmdPlayAnim(char *script)
{
    int anim_idx = G10_Atoi(script + 96);
    char *actor = OV_PTR_AT(char *, OV_PTR_AT(char *, script, 672), 752);

    if (actor)
        PlayerBase_PlayBankAnim(actor, anim_idx, OV_U32_AT(actor, 212), 0);
}
