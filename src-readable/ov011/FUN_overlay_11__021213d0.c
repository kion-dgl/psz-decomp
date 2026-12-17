// FUN_overlay_11__021213d0 - readable. matched: src/ov011/FUN_overlay_11__021213d0.c
/* Increment a bounded option spinner, wrapping back to 0 past its maximum value. */
#define OV_SELF_021213D0
#include "psz_ov011.h"

unsigned int CharCreate_SpinnerNext(CharCreateSpinner *spinner)
{
    if (spinner->value < spinner->max_val)
        spinner->value++;
    else
        spinner->value = 0;
    return spinner->value;
}
