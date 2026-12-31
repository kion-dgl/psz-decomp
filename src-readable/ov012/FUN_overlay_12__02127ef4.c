// FUN_overlay_12__02127ef4 - readable. matched: src/ov012/FUN_overlay_12__02127ef4.c
/* Unload the Custom Shop message bank, child canvas, and sprite resources. */
#define OV_SELF_02127EF4
#include "psz_ov012_b.h"

void *CityFacB_CustomMenu_DestroyRes(char *obj) {
    void *manager,*ptr;
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_CustomResVtbl);
    manager=Gp2_MsgMgrGetInstance();
    if(manager&&*OV_S32PTR((obj+4))>=0) {
        MsgMgr_UnloadBank(manager,*OV_S32PTR((obj+4)));
        *OV_S32PTR((obj+4))=-1;
    }
    ptr=*OV012B_VPPTR((obj+16));
    if(ptr) {
        if(ptr)OV012B_VCALL1_PTR(ptr);
        *OV012B_VPPTR((obj+16))=0;
    }
    CityFac_CustomRes_ReleaseGfx(obj);
    crt_destroy_array(obj+20,2,4,UiV6_TouchMenuBaseDtor);
    psz_delete(obj);
    return obj;
}
