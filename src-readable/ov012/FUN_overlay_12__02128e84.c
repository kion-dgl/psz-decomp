// FUN_overlay_12__02128e84 - readable. matched: src/ov012/FUN_overlay_12__02128e84.c
/* Construct the Storage facility controller and draw its initial menu. */
#define OV_SELF_02128E84
#include "psz_ov012_b.h"

void *CityFacB_StorageCtrl_Ctor(char *obj, int mode) {
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_StorageCtrlVtbl);
    *OV_S32PTR((obj+4))=0;
    *OV_S32PTR((obj+8))=0;
    *OV_S32PTR((obj+12))=0;
    *OV_S32PTR((obj+16))=0;
    *OV_S32PTR((obj+20))=0;
    *OV_S32PTR((obj+24))=0;
    CityFacB_StorageRes_Ctor(obj+28);
    CityFacB_DialogCanvas_Ctor(obj+48);
    QuestBanner_CreateGlobal();
    *OV_S32PTR((obj+20))=mode;
    CityFacB_StorageRes_LoadMsgBank(obj+28);
    CityFacB_StorageRes_LoadPrimaryGfx(obj+28);
    CityFacB_DialogCanvas_BuildMenuLabels(obj+48,obj+28);
    CityFacB_DialogCanvas_DrawMenuButtons(obj+48,obj+28,*OV_S32PTR((obj+12)),*OV_S32PTR((obj+20)));
    return obj;
}
