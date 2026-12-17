// FUN_overlay_15__021320f8 - readable. matched: src/ov015/FUN_overlay_15__021320f8.c
/* Convert an ASCII hex digit ('0'-'9', 'A'-'F', 'a'-'f') to its 4-bit value. */
#define OV_SELF_021320F8
#include "psz_ov015_b.h"

unsigned int WifiPlayB_HexCharToNibble(unsigned int c) {
    if(c<=57)return c-48;
    if(c<=70)return c-55;
    return c-87;
}
