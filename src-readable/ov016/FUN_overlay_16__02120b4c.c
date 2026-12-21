// FUN_overlay_16__02120b4c - readable. matched: src/ov016/FUN_overlay_16__02120b4c.c
/* Reset the credits script reader to active line 0 with an unbound message bank handle. */
#define OV_SELF_02120B4C
#include "psz_ov016.h"

void MovieCreditsScript_Reset(unsigned int *script)
{
    script[1] = 1;
    script[0] = 0;
    script[2] = 0;
    script[3] = ~0u;
}
