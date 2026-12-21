// FUN_overlay_12__021365a4 - readable. matched: src/ov012/FUN_overlay_12__021365a4.c
/* Format a positive integer into a null-terminated decimal ASCII string with capacity limit. */
#define OV_SELF_021365A4
#include "psz_ov012_c.h"

void CityFacC_PassReward_FormatDecimal(char *out, int capacity, int value)
{
    signed char digits[8];
    int cur_limit = capacity - 1;
    if (out && cur_limit > 0) {
        int last = 0, i = 0;
        int num_items;
        while (value > 0 && i < cur_limit) {
            last = i;
            digits[i] = (signed char)(value % 10 + 48);
            value /= 10;
            i++;
        }
        num_items = 0;
        if (last >= 0)
            while (last >= 0) out[num_items++] = digits[last--];
        out[num_items] = 0;
    }
}
