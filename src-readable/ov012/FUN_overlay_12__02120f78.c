// FUN_overlay_12__02120f78 - readable. matched: src/ov012/FUN_overlay_12__02120f78.c
/* Release loaded hub 2D resource handles and unload the hub message bank. */
#define OV_SELF_02120F78
#define OV012A_V_G2DRESMGR_RELEASEHANDLE_1
#include "psz_ov012_a.h"

void CityFacA_HubReleaseAssets(int *self)
{
    int *child;void *manager;
    self[17]=0;
    if(self[7]!=-1){G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),self+7);self[7]=-1;}
    if(self[8]!=-1){G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),self+8);self[8]=-1;}
    child=OV_PTR(int *, self[9]);if(child){if(child)OV012A_VCALL_DTOR1(child);self[9]=0;}
    manager=Gp2_MsgMgrGetInstance();if(manager&&self[10]>=0){MsgMgr_UnloadBank(manager,self[10]);self[10]=-1;}
}
