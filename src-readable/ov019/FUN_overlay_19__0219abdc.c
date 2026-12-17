// FUN_overlay_19__0219abdc - readable. matched: src/ov019/FUN_overlay_19__0219abdc.c
/* Clear a 12-byte Dark Falz action command to sentinel target values and return -1. */
#define OV_SELF_0219ABDC
#include "psz_ov019.h"

int BossDarkFalz_ActionCmdClear(unsigned int *cmd)
{
    Mem_FillZeroBytes(cmd, 0, 12);
    cmd[1] = ~0U;
    cmd[2] = ~0U;
    return -1;
}
