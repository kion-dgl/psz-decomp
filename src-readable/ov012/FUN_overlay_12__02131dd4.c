// FUN_overlay_12__02131dd4 - readable. matched: src/ov012/FUN_overlay_12__02131dd4.c
/* Secondary non-deleting destructor forwarding to TaskMgrBase_Dtor. */
#define OV_SELF_02131DD4
#include "psz_ov012_c.h"

char *CityFacC_FacTask_DtorB(char *self)
{
    TaskMgrBase_Dtor(self);
    return self;
}
