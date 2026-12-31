// FUN_overlay_7__0211fc38 - readable. matched: src/ov007/FUN_overlay_7__0211fc38.c
/* Count how many of the two low action-availability flag bits are enabled. */
#define OV_SELF_0211FC38
#include "psz_ov007.h"

int ResultScreen_ActionMenuCountOptions(char *menu)
{
    int enabled_count = 0;
    int bit_idx;
    unsigned int option_mask = OV_U32_AT(menu, 160);

    for (bit_idx = 0; bit_idx < 2; bit_idx++)
        if (option_mask & (1 << bit_idx))
            enabled_count++;
    return enabled_count;
}
