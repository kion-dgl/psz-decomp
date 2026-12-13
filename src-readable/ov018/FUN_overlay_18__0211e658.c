// FUN_overlay_18__0211e658 - readable. matched: src/ov018/FUN_overlay_18__0211e658.c
/* Advance an option range value by one, wrapping back to zero past the maximum. */
#define OV_SELF_0211E658
#include "psz_ov018.h"

unsigned int WirelessMenu_OptionRangeNext(WirelessMenuOptionRange *range)
{
    if (range->value < range->max_value)
        range->value++;
    else
        range->value = 0;
    return range->value;
}
