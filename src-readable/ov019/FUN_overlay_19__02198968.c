// FUN_overlay_19__02198968 - readable. matched: src/ov019/FUN_overlay_19__02198968.c
/* Return 1 if Dark Falz's current AI action is command 15 variant 2 (orb bounce scatter). */
#define OV_SELF_02198968
#include "psz_ov019.h"

int BossDarkFalz_IsOrbScatterCommand(unsigned int *actor_words)
{
    BossDarkFalzActionCmd active_cmd;

    BossDarkFalz_CopyActionCmd(&active_cmd, OV_OFF_PTR(actor_words[4], 0x64));
    if (active_cmd.kind != 15)
        return 0;
    if (active_cmd.variant != 2)
        return 0;
    return 1;
}
