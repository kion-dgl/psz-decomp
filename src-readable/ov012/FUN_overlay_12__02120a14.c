// FUN_overlay_12__02120a14 - readable. matched: src/ov012/FUN_overlay_12__02120a14.c
/* Run the sub-facility screen base destructor without freeing memory. */
#define OV_SELF_02120A14
#include "psz_ov012_a.h"

char *CityFacA_SubFacilityDtorBase(char *self)
{
    CityFacA_ScreenBaseNoOpDtor(self);
    return self;
}
