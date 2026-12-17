// FUN_overlay_12__0211eb84 - readable. matched: src/ov012/FUN_overlay_12__0211eb84.c
/* Release a Blowfish cipher instance via the global allocator. */
#define OV_SELF_0211EB84
#include "psz_ov012_a.h"

char *CityFacA_BlowfishDtor(char *self)
{
    psz_delete(self);
    return self;
}
