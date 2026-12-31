// FUN_overlay_22__0219c900 - readable. matched: src/ov022/FUN_overlay_22__0219c900.c
/* Initialize a 4-byte Chaos state command buffer with default sentinel values. */
#define OV_SELF_0219C900
#include "psz_ov022.h"

void *BossMech_ChaosCmdInit(signed char *self)
{
    self[0]=0;
    self[1]=-1;
    self[2]=0;
    self[3]=0;
    return self;
}
