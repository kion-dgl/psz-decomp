// FUN_overlay_22__0219f12c - readable. matched: src/ov022/FUN_overlay_22__0219f12c.c
/* Initialize a 4-byte boss network packet header prefix. */
#define OV_SELF_0219F12C
#include "psz_ov022.h"

void BossMech_NetPacketInitHdr(char *p)
{
    *(char *)(p + 0) = 1;
    *(char *)(p + 1) = 0;
    *(char *)(p + 2) = 0;
    *(char *)(p + 3) = 0;
}
