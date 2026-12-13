// FUN_overlay_16__021200d4 - readable. matched: src/ov016/FUN_overlay_16__021200d4.c
/* Construct the credits controller by clearing 8 header words and initializing the embedded script reader. */
#define OV_SELF_021200D4
#include "psz_ov016.h"

void *MovieCredits_Ctor(unsigned int *credits)
{
    credits[0] = 0;
    credits[1] = 0;
    credits[2] = 0;
    credits[3] = 0;
    credits[4] = 0;
    credits[5] = 0;
    credits[6] = 0;
    credits[7] = 0;
    MovieCreditsScript_Ctor(credits + 8);
    return credits;
}
