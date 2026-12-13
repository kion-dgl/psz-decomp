// FUN_overlay_12__02131dc0 - readable. matched: src/ov012/FUN_overlay_12__02131dc0.c
/* Deleting destructor for a facility UI task node. */
#define OV_SELF_02131DC0
#include "psz_ov012_c.h"

char *CityFacC_FacTask_DelDtor(char *self)
{
    TaskMgrBase_Dtor(self);
    psz_free_secondary(self);
    return self;
}
