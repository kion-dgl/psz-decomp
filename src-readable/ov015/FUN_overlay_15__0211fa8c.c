// FUN_overlay_15__0211fa8c - readable. matched: src/ov015/FUN_overlay_15__0211fa8c.c
/* Decode a variable-length big-endian unsigned integer. */
#define OV_SELF_0211FA8C
#include "psz_ov015_a.h"

unsigned int WifiPlayA_ReadBeUint(const unsigned char *p, int count) {
    unsigned int value = 0;
    int i;
    const unsigned char *q = p + (count - 1);
    for (i = 0; i < count; i++)
        value = (value << 8) + *q--;
    return value;
}
