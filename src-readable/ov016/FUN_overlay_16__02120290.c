// FUN_overlay_16__02120290 - readable. matched: src/ov016/FUN_overlay_16__02120290.c
/* Destruct the credits controller by destroying its embedded script reader and returning itself. */
#define OV_SELF_02120290
#include "psz_ov016.h"

void *MovieCredits_Dtor(char *credits)
{
    MovieCreditsScript_Dtor(credits + 32);
    return credits;
}
