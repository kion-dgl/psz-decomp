// FUN_overlay_18__0211e648 - readable. matched: src/ov018/FUN_overlay_18__0211e648.c
/* Initialize an option range with its maximum bound and clamped starting value. */
#define OV_SELF_0211E648
#include "psz_ov018.h"

void WirelessMenu_OptionRangeInit(WirelessMenuOptionRange *range, unsigned int max_val, unsigned int initial)
{
    if (initial <= max_val)
        range->value = initial;
    else
        range->value = 0;
    range->max_value = max_val;
}
