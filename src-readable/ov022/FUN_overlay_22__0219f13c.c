// FUN_overlay_22__0219f13c - readable. matched: src/ov022/FUN_overlay_22__0219f13c.c
/* Initialize a 4-byte network sub-unit command payload with default sentinels. */
#define OV_SELF_0219F13C
#include "psz_ov022.h"

void *BossMech_NetCmd4Init(signed char *self)
{
    self[0]=0;
    self[1]=-1;
    self[2]=0;
    self[3]=0;
    return self;
}
