// FUN_overlay_12__02126fcc - readable. matched: src/ov012/FUN_overlay_12__02126fcc.c
/* Free a weapon fortification helper object via the global allocator. */
#define OV_SELF_02126FCC
#include "psz_ov012_a.h"

char *CityFacA_FortifyHelperDtor1(char *self)
{
    psz_delete(self);
    return self;
}
