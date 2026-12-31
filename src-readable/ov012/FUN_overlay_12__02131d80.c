// FUN_overlay_12__02131d80 - readable. matched: src/ov012/FUN_overlay_12__02131d80.c
/* Construct the base facility UI task node with vtable, type tag, and fade state. */
#define OV_SELF_02131D80
#include "psz_ov012_c.h"

void *CityFacC_FacTask_Ctor(unsigned int *obj, void *owner, unsigned int mode)
{
    TaskNode_Ctor(obj,owner);
    obj[0]=((unsigned int)g_CityFacC_FacTaskVtable);
    obj[8]=mode;
    obj[9]=0;
    obj[10]=0;
    obj[11]=0;
    obj[12]=-1;
    obj[13]=-1;
    obj[14]=0;
    obj[15]=0;
    obj[3]=*OV012C_U32PTR(g_CityFacC_FacTaskTypeTag);
    return obj;
}
