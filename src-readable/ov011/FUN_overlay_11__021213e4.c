// FUN_overlay_11__021213e4 - readable. matched: src/ov011/FUN_overlay_11__021213e4.c
/* Decrement a bounded option spinner, wrapping around to its maximum value below 0. */
#define OV_SELF_021213E4
#include "psz_ov011.h"

unsigned int CharCreate_SpinnerPrev(CharCreateSpinner *spinner)
{
    if (spinner->value)
        spinner->value--;
    else
        spinner->value = spinner->max_val;
    return spinner->value;
}
