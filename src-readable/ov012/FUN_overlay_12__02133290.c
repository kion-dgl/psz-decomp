// FUN_overlay_12__02133290 - readable. matched: src/ov012/FUN_overlay_12__02133290.c
/* Construct the quantity picker popup, patch its cell sprites, and compute digit count. */
#define OV_SELF_02133290
#include "psz_ov012_c.h"

void *CityFacC_QtyPopup_Ctor(int *self, void *owner, const int *cfg)
{
    int i,val;
    CityFacC_FacTask_Ctor(self,owner,0);
    self[0]=((unsigned int)g_CityFacC_QtyPopupVtable);
    *(Args *)(self+16)=*(const Args *)cfg;
    self[23]=0;
    self[24]=0;
    self[25]=0;
    self[26]=-1;
    self[27]=-1;
    FbMem_ZeroBytes(self+28,8);
    self[30]=0;
    self[31]=1;
    self[32]=15;
    for(i=0;i<2;i++)self[28+i]=0;
    val=cfg[2];
    for(i=0;i<10;i++) {
        if(val>0)self[25]++;
        val/=10;
    }
    if(self[25]==0)self[25]=1;
    self[23]=cfg[4];
    CityFacC_SpriteMgr_PatchCellList(OV_CVPTR(g_CityFacC_QtyPopupCellPatch),11);
    if(CityFacC_SpriteMgr_GetHandle(2)!=-1) {
        self[26]=0;
        self[27]=CityFacC_SpriteMgr_GetHandle(2);
    } else if(CityFacC_SpriteMgr_GetHandle(5)!=-1) {
        self[26]=1;
        self[27]=CityFacC_SpriteMgr_GetHandle(5);
    }
    return self;
}
