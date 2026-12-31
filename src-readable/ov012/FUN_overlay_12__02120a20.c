// FUN_overlay_12__02120a20 - readable. matched: src/ov012/FUN_overlay_12__02120a20.c
/* Run the sub-facility screen base destructor and free the instance. */
#define OV_SELF_02120A20
#include "psz_ov012_a.h"

char *CityFacA_SubFacilityDtorDel(char *self)
{
    CityFacA_ScreenBaseNoOpDtor(self);
    psz_delete(self);
    return self;
}
