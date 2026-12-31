// FUN_overlay_10__02120fb4 - readable. matched: src/ov010/FUN_overlay_10__02120fb4.c
/* Copy a 10-halfword wide nickname buffer and null-terminate slot 8. */
#define OV_SELF_02120FB4
#include "psz_ov010.h"

void *WifiMenu_CopyWideName10(unsigned short *dstName, const unsigned short *srcName)
{
    OV_PTR_AT(WifiMenuWideName9, dstName, 0) = OV_PTR_AT(const WifiMenuWideName9, srcName, 0);
    dstName[9] = srcName[9];
    dstName[8] = 0;
    return dstName;
}
