// FUN_overlay_22__0219f1f0 - readable. matched: src/ov022/FUN_overlay_22__0219f1f0.c
/* Initialize a 4-byte unsigned command payload buffer with default sentinels. */
#define OV_SELF_0219F1F0
#include "psz_ov022.h"

void *BossMech_NetCmd4InitU8(unsigned char *self)
{
    signed char *s=OV_PTR(signed char *, self);
    s[0]=0;
    s[1]=0xff;
    s[2]=0;
    s[3]=0;
    return self;
}
