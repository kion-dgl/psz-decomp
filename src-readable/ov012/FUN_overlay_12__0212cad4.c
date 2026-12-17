// FUN_overlay_12__0212cad4 - readable. matched: src/ov012/FUN_overlay_12__0212cad4.c
/* Construct the Collector/Catalog manager, reset VRAM, and open its UI layers. */
#define OV_SELF_0212CAD4
#include "psz_ov012_b.h"

void *CityFacB_CatalogMgr_Ctor(char *obj, void *parent) {
    TaskNode_Ctor(obj,parent);
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_CatalogMgrVtbl);
    *OV_S32PTR((obj+32))=0;
    *OV_S32PTR((obj+36))=-1;
    CityFacB_CatalogProgress_Reset(obj+40);
    TextTable_Ctor(obj+236,OV012B_SYM_VPTR(g_CityFacB_CatalogMsgBankPath));
    CityFacB_CatalogHw_SetTexPlttBank();
    CityFacB_TextMgr_Create(0);
    CityFac_GfxBank_Create(0);
    QuestBanner_CreateGlobal();
    return obj;
}
