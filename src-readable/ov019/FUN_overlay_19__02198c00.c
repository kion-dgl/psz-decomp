// FUN_overlay_19__02198c00 - readable. matched: src/ov019/FUN_overlay_19__02198c00.c
/* Zero a 12-byte Dark Falz sub-event command and set its variant and target slots to -1. */
#define OV_SELF_02198C00
#include "psz_ov019.h"

int BossDarkFalz_ResetSubEventCmd(char *cmd)
{
    Mem_FillZeroBytes(cmd, 0, 12);
    cmd[2] = -1;
    OV_U32_AT(cmd, 4) = ~0U;
    OV_U32_AT(cmd, 8) = ~0U;
    return -1;
}
