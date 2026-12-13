// FUN_overlay_12__02136854 - readable. matched: src/ov012/FUN_overlay_12__02136854.c
/* Construct a facility dialog task, copying initial descriptor parameters. */
#define OV_SELF_02136854
#include "psz_ov012_c.h"

void *CityFacC_FacDialog_Ctor(unsigned char *self, void *owner, const Params *params)
{
    CityFacC_FacTask_Ctor(self,owner,0);
    *OV012C_S32PTR(self)=((unsigned int)g_CityFacC_FacDialogVtable);
    *OV012C_S32PTR((self+64))=params->v[3];
    *OV012C_S32PTR((self+68))=0;
    *(Params *)(self+72)=*params;
    FbMem_ZeroBytes(self+108,256);
    CityFacC_FacDialog_Configure(self,params);
    return self;
}
