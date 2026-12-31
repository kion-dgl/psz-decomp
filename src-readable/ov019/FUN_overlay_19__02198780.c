// FUN_overlay_19__02198780 - readable. matched: src/ov019/FUN_overlay_19__02198780.c
/* Build and send a sub-event packet notifying peers that the local player was trapped in an orbit orb. */
#define OV_SELF_02198780
#include "psz_ov019.h"

void BossDarkFalz_SendOrbCapturePacket(void *actor, int orb_slot)
{
    BossDarkFalzActionCmd cmd;

    Mem_FillZeroBytes(&cmd, 0, 12);
    cmd.variant = -1;
    cmd.primary_target = -1;
    cmd.alternate_target = -1;
    cmd.kind = 1;
    cmd.immediate = 5;
    cmd.primary_target = G8NetMode_GetLocalSlot(g_BossDarkFalz_GameConfig);
    cmd.variant = orb_slot;
    BossDarkFalz_SendSubEventPacket(actor, &cmd);
}
