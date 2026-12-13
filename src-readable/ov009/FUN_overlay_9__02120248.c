// FUN_overlay_9__02120248 - readable. matched: src/ov009/FUN_overlay_9__02120248.c
/* Test whether a bit index in [0, 256) is set in a 256-bit save progress flag bitset. */
#define OV_SELF_02120248
#include "psz_ov009.h"

#ifdef __cplusplus
extern "C" {
#endif
int OptionMenu_TestFlagBit(OptionMenuFlagBitset *bitset, int bit_index)
{
    int in_range;
    int is_set;

    if (bit_index < 0)
        in_range = 0;
    else if (bit_index >= 256)
        in_range = 0;
    else
        in_range = 1;
    if (in_range)
        is_set = (bitset->words[bit_index / 32] & (1U << (bit_index % 32))) != 0;
    else
        is_set = 0;
    return is_set;
}
#ifdef __cplusplus
}
#endif
