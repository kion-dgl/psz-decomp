// FUN_overlay_19__0219abf4 - readable. matched: src/ov019/FUN_overlay_19__0219abf4.c
/* Zero a 12-byte Dark Falz action command and initialize its variant and target slots to -1. */
#define OV_SELF_0219ABF4
#include "psz_ov019.h"

void *BossDarkFalz_ActionCmdInitWithVariant(char *cmd)
{
    Mem_FillZeroBytes(cmd, 0, 12);
    cmd[2] = -1;
    OV_U32_AT(cmd, 4) = ~0U;
    OV_U32_AT(cmd, 8) = ~0U;
    return cmd;
}
