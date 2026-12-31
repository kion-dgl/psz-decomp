// FUN_overlay_18__0211e66c - readable. matched: src/ov018/FUN_overlay_18__0211e66c.c
/* Step an option range value backward by one, wrapping to max_value from zero. */
#define OV_SELF_0211E66C
#include "psz_ov018.h"

unsigned int WirelessMenu_OptionRangePrev(WirelessMenuOptionRange *range)
{
    unsigned int next_val = range->value;
    if (next_val)
        next_val--;
    else
        next_val = range->max_value;
    range->value = next_val;
    return OV018_VOLATILE_U32_DEREF(range);
}
