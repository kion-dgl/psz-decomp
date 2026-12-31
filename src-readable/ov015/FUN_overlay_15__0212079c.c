// FUN_overlay_15__0212079c - readable. matched: src/ov015/FUN_overlay_15__0212079c.c
/* Convert a 16-bit integer from host to network byte order. */
#define OV_SELF_0212079C
#include "psz_ov015_a.h"

unsigned int WifiPlayA_Htons(int value) {
    return (unsigned short)((unsigned char)(value >> 8) | (((unsigned int)value << 8) & 0xff00));
}
