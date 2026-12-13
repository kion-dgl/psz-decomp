// FUN_overlay_12__02122e18 - readable. matched: src/ov012/FUN_overlay_12__02122e18.c
/* Free a soft-keyboard 2D cursor instance. */
#define OV_SELF_02122E18
#include "psz_ov012_a.h"

char *CityFacA_SoftKbdCursorDtor(char *self)
{
    psz_delete(self);
    return self;
}
