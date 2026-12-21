// FUN_overlay_12__02120958 - readable. matched: src/ov012/FUN_overlay_12__02120958.c
/* Run the base facility screen destructor and free the instance. */
#define OV_SELF_02120958
#include "psz_ov012_a.h"

char *CityFacA_FacilityScreenDtorDel(char *self)
{
    CityFacA_ScreenBaseNoOpDtor(self);
    psz_delete(self);
    return self;
}
