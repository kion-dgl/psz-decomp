// FUN_overlay_12__0212f904 - readable. matched: src/ov012/FUN_overlay_12__0212f904.c
/* Construct the item catalog viewer, counting discovered items across all 17 categories. */
#define OV_SELF_0212F904
#include "psz_ov012_c.h"

void *CityFacC_ItemCatalog_Ctor(unsigned char *self, void *parent)
{
    unsigned char *save;
    int idx;
    void *child;
    CityFacC_FacTask_Ctor(self,parent,0);
    *OV012C_U32PTR(self)=((unsigned int)g_CityFacC_ItemCatalogVtable);
    *OV012C_S32PTR((self+64))=0;
    *OV012C_S32PTR((self+68))=-1;
    *OV012C_S32PTR((self+72))=-1;
    *OV012C_S32PTR((self+76))=0;
    FbMem_ZeroBytes(self+80,68);
    *OV012C_S32PTR((self+148))=0;
    *OV012C_S32PTR((self+152))=0;
    *OV012C_S32PTR((self+156))=0;
    *OV012C_S32PTR((self+164))=0;
    CityFacC_ScrollList_Reset(self+168);
    *OV012C_S32PTR((self+184))=-1;
    *OV012C_S32PTR((self+188))=1;
    *OV012C_S32PTR((self+192))=0;
    *OV012C_S32PTR((self+196))=0;
    *OV012C_S32PTR((self+200))=0;
    *OV012C_S32PTR((self+204))=0;
    *OV012C_S32PTR((self+208))=0;
    *OV012C_S32PTR((self+212))=0;
    *OV012C_S32PTR((self+216))=0;
    *OV012C_S32PTR((self+220))=0;
    *OV012C_S32PTR((self+224))=0;
    save=OV_U8PTR(PlayRecord_GetActive())+36;
    for(idx=0;idx<17;idx++) {
        *OV012C_U32PTR((self+80+4*idx))=CityFacC_ItemCatalog_CountDiscovered(save,idx+1);
    }
    child=HeapSys_AllocSmall(32);
    if(child)child=TaskNode_CtorAlt(child,g_FaAppReceiverPtr);
    *OV012C_VPPTR((self+212))=child;
    CityFacC_FacTask_StartFadeOut(self,1);
    return self;
}
