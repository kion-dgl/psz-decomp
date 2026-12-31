// FUN_overlay_19__021989b4 - readable. matched: src/ov019/FUN_overlay_19__021989b4.c
/* Return 1 if Dark Falz's current AI action is command 15 variant 1 (fast orbit spin). */
#define OV_SELF_021989B4
#include "psz_ov019.h"

int BossDarkFalz_IsOrbSpinFastCommand(unsigned int *actor_words)
{
    BossDarkFalzActionCmd active_cmd;

    BossDarkFalz_CopyActionCmd(&active_cmd, OV_OFF_PTR(actor_words[4], 0x64));
    if (active_cmd.kind != 15)
        return 0;
    if (active_cmd.variant != 1)
        return 0;
    return 1;
}
