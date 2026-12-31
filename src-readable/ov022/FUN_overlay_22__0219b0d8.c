// FUN_overlay_22__0219b0d8 - readable. matched: src/ov022/FUN_overlay_22__0219b0d8.c
/* Initialize a 4-byte Mobius state command buffer with default sentinel values. */
#define OV_SELF_0219B0D8
#include "psz_ov022.h"

void *BossMech_MobiusCmdInit(signed char *self)
{
    self[0]=0;
    self[1]=-1;
    self[2]=0;
    self[3]=0;
    return self;
}
