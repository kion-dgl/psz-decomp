// FUN_overlay_19__0219abc4 - readable. matched: src/ov019/FUN_overlay_19__0219abc4.c
/* Zero a 12-byte Dark Falz action command and initialize its two target fields to -1. */
#define OV_SELF_0219ABC4
#include "psz_ov019.h"

void *BossDarkFalz_ActionCmdInit(unsigned int *cmd)
{
    Mem_FillZeroBytes(cmd, 0, 12);
    cmd[1] = ~0U;
    cmd[2] = ~0U;
    return cmd;
}
