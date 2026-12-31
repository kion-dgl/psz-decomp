// FUN_overlay_12__02129930 - readable. matched: src/ov012/FUN_overlay_12__02129930.c
/* Construct the trade partner lobby window and register its 2D sprites. */
#define OV_SELF_02129930
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_TradeLobby_Ctor(char *obj, void *parent) {
    int i;
    CityFac_Task_Ctor(obj,parent,0);
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_TradeLobbyVtbl);
    *OV_S32PTR((obj+64))=0;
    *OV_S32PTR((obj+68))=0;
    *OV_S32PTR((obj+72))=0;
    FbMem_ZeroBytes(obj+76,16);
    *OV_S32PTR((obj+92))=1;
    *OV_S32PTR((obj+96))=1;
    *OV_S32PTR((obj+100))=0;
    *OV_S32PTR((obj+104))=0;
    *OV_S32PTR((obj+108))=-1;
    for(i=0;i<4;i++)*OV_S32PTR((obj+76+4*i))=0;
    (OV_PTR(Scope_overlay_12__02129930 *, obj))->invoke();
    CityFac_GfxBank_RegisterTable(OV012B_SYM_VPTR(g_CityFacB_TradeLobbyGfxRec),1);
    return obj;
}

#ifdef __cplusplus
}
#endif
