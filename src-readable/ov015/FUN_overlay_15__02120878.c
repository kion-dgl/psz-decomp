// FUN_overlay_15__02120878 - readable. matched: src/ov015/FUN_overlay_15__02120878.c
/* Zero out a WCM access-point status header. */
#define OV_SELF_02120878
#include "psz_ov015_a.h"

void WifiPlayA_WcmResetApInfo(char *p)
{
    OV_S32_AT(p, 0) = 0;
    OV_S16_AT(p, 4) = 0;
    OV_S16_AT(p, 6) = 0;
}
