// FUN_overlay_11__021213c0 - readable. matched: src/ov011/FUN_overlay_11__021213c0.c
/* Initialize a bounded option spinner with its maximum value and clamped initial selection. */
#define OV_SELF_021213C0
#include "psz_ov011.h"

void CharCreate_SpinnerInit(CharCreateSpinner *spinner, unsigned int max_val, unsigned int init_val)
{
    if (init_val <= max_val)
        spinner->value = init_val;
    else
        spinner->value = 0;
    spinner->max_val = max_val;
}
