// FUN_overlay_19__0219b078 - readable. matched: src/ov019/FUN_overlay_19__0219b078.c
/* Store an incoming action command into Dark Falz's pending slot and dispatch immediately if flagged. */
#define OV_SELF_0219B078
#include "psz_ov019.h"

void BossDarkFalz_AiReceiveCmd(char *ai_ctrl, void *cmd)
{
    BossDarkFalz_AiCopyCmd(OV_OFF_PTR(ai_ctrl, 0x70), cmd);
    if (OV_S8_AT(ai_ctrl, 0x71))
        BossDarkFalz_AiDispatchCmd(ai_ctrl);
}
