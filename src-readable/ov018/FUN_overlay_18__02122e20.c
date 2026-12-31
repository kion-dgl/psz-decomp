// FUN_overlay_18__02122e20 - readable. matched: src/ov018/FUN_overlay_18__02122e20.c
/* Copy 8 bytes of appearance selection fields from source to destination. */
#define OV_SELF_02122E20
#include "psz_ov018.h"

void *WirelessMenu_AppearanceCopyFields(unsigned char *dst, const unsigned char *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    return dst;
}
