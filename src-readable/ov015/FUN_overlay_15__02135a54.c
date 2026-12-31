// FUN_overlay_15__02135a54 - readable. matched: src/ov015/FUN_overlay_15__02135a54.c
/* Extract the 9-bit X and 8-bit Y coordinates from an indexed OAM entry. */
#define OV_SELF_02135A54
#include "psz_ov015_b.h"

void WifiPlayB_GetSpriteOamPos(void **p, unsigned int index, unsigned int *upper, unsigned int *low) {
    unsigned int *data=p[2];
    *upper=(data[index*2]&0x01ff0000)>>16;
    *low=OV_U8(data[index*2]);
}
