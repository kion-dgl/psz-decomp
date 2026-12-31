// FUN_overlay_15__021207dc - readable. matched: src/ov015/FUN_overlay_15__021207dc.c
/* Convert a 16-bit integer from network to host byte order. */
#define OV_SELF_021207DC
#include "psz_ov015_a.h"

unsigned int WifiPlayA_Ntohs(int value) {
    return (unsigned short)((unsigned char)(value >> 8) | (((unsigned int)value << 8) & 0xff00));
}
