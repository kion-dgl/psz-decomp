// FUN_overlay_12__0213691c - readable. matched: src/ov012/FUN_overlay_12__0213691c.c
/* Deleting destructor for a facility dialog task. */
#define OV_SELF_0213691C
#include "psz_ov012_c.h"

char *CityFacC_FacDialog_DelDtor(char *self)
{
    CityFacC_FacTask_DtorB(self);
    psz_free_secondary(self);
    return self;
}
