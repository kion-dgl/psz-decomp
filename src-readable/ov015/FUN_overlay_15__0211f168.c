// FUN_overlay_15__0211f168 - readable. matched: src/ov015/FUN_overlay_15__0211f168.c
/* Increment unmasked bits while preserving masked bits in a counter. */
#define OV_SELF_0211F168
#include "psz_ov015_a.h"

unsigned int WifiPlayA_AossAdvanceMaskedBits(unsigned int value,unsigned int mask) {
    unsigned int fixed=value&mask;
    unsigned int inverse=~mask;
    unsigned int next=((value&inverse)+1)|fixed;
    if(next>=(inverse|fixed))next=fixed|1;
    return next;
}
