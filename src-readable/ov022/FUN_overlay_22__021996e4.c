// FUN_overlay_22__021996e4 - readable. matched: src/ov022/FUN_overlay_22__021996e4.c
/* Copy an 8-byte Humilias core state command buffer. */
#define OV_SELF_021996E4
#include "psz_ov022.h"

void BossMech_CoreCopyCmd8(signed char *destination,signed char *source)
{
    destination[0]=source[0];
    destination[1]=source[1];
    destination[2]=source[2];
    destination[3]=source[3];
    destination[4]=source[4];
    destination[5]=source[5];
    destination[6]=source[6];
    destination[7]=source[7];
}
