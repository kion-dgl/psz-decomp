// FUN_overlay_16__02120b38 - readable. matched: src/ov016/FUN_overlay_16__02120b38.c
/* Construct the credits script reader by zeroing state words and invalidating the bank handle. */
#define OV_SELF_02120B38
#include "psz_ov016.h"

void *MovieCreditsScript_Ctor(unsigned int *script)
{
    script[0] = 0;
    script[1] = 0;
    script[2] = 0;
    script[3] = ~0u;
    return script;
}
