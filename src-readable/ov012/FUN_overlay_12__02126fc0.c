// FUN_overlay_12__02126fc0 - readable. matched: src/ov012/FUN_overlay_12__02126fc0.c
/* Free a weapon fortification helper object via the global allocator. */
#define OV_SELF_02126FC0
#include "psz_ov012_a.h"

char *CityFacA_FortifyHelperDtor0(char *self)
{
    psz_delete(self);
    return self;
}
