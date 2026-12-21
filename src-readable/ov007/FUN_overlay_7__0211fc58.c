// FUN_overlay_7__0211fc58 - readable. matched: src/ov007/FUN_overlay_7__0211fc58.c
/* Map the current action menu cursor position to its corresponding enabled option bit index. */
#define OV_SELF_0211FC58
#include "psz_ov007.h"

int ResultScreen_ActionMenuGetOptionIndex(unsigned int *menu)
{
    unsigned int remaining = menu[1];
    int bit_idx;

    for (bit_idx = 0; bit_idx < 2; bit_idx++) {
        if (menu[40] & (1U << bit_idx)) {
            if (!remaining)
                break;
            remaining--;
        }
    }
    return bit_idx;
}
