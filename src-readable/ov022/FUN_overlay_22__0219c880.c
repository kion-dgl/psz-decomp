// FUN_overlay_22__0219c880 - readable. matched: src/ov022/FUN_overlay_22__0219c880.c
/* Store two byte parameters into a 2-byte Mobius command payload. */
#define OV_SELF_0219C880
#include "psz_ov022.h"

void BossMech_MobiusPackPair(unsigned char *p,int a,int b)
{
    p[0]=a;
    p[1]=b;
}
