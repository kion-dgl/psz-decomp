// FUN_overlay_12__02131db4 - readable. matched: src/ov012/FUN_overlay_12__02131db4.c
/* Non-deleting base destructor for a facility UI task node. */
#define OV_SELF_02131DB4
#include "psz_ov012_c.h"

char *CityFacC_FacTask_DtorA(char *self)
{
    TaskMgrBase_Dtor(self);
    return self;
}
