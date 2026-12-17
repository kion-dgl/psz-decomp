// FUN_overlay_20__02198664 - readable. matched: src/ov020/FUN_overlay_20__02198664.c
/* Initialize the four-byte base header of a BossReyburn network packet. */
#define OV_SELF_02198664
#include "psz_ov020.h"

void BossReyburn_PacketInitBase(char *p)
{
    *OV_CPTR((p + 0)) = 1;
    *OV_CPTR((p + 1)) = 0;
    *OV_CPTR((p + 2)) = 0;
    *OV_CPTR((p + 3)) = 0;
}
