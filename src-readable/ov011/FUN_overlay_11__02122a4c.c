// FUN_overlay_11__02122a4c - readable. matched: src/ov011/FUN_overlay_11__02122a4c.c
/* Copy 8 consecutive appearance bytes from source to destination and return destination. */
#define OV_SELF_02122A4C
#include "psz_ov011.h"

void *CharCreate_AppearanceCopyBytes8(unsigned char *dst_bytes, const unsigned char *src_bytes)
{
    dst_bytes[0] = src_bytes[0];
    dst_bytes[1] = src_bytes[1];
    dst_bytes[2] = src_bytes[2];
    dst_bytes[3] = src_bytes[3];
    dst_bytes[4] = src_bytes[4];
    dst_bytes[5] = src_bytes[5];
    dst_bytes[6] = src_bytes[6];
    dst_bytes[7] = src_bytes[7];
    return dst_bytes;
}
