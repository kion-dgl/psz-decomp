// FUN_overlay_12__0212094c - readable. matched: src/ov012/FUN_overlay_12__0212094c.c
/* Run the base facility screen destructor without freeing memory. */
#define OV_SELF_0212094C
#include "psz_ov012_a.h"

char *CityFacA_FacilityScreenDtorBase(char *self)
{
    CityFacA_ScreenBaseNoOpDtor(self);
    return self;
}
