// FUN_overlay_12__02126340 - readable. matched: src/ov012/FUN_overlay_12__02126340.c
/* Construct the Element Synthesis shop UI and acquire shared sub-widgets. */
#define OV_SELF_02126340
#define OV012A_V_CITYFACA_OVERLAYTEXT_CREATE_1
#include "psz_ov012_a.h"

void *CityFacA_ElemSynthCtor(unsigned *p, CityFacA_Resource_02126340 *resource){CityFacA_Config_02126340 config;CityFacA_Resource_02126340 *r;void *surface;char *text;
 p[0]=((unsigned int)g_CityFacA_ElemSynthVtbl);p[1]=0;p[2]=0;*(CityFacA_Resource_02126340 **)(p+3)=resource;p[4]=-1;p[5]=-1;p[6]=0;p[7]=0;g_CityFacA_ElemSynthInstance=p;
 CityFacA_OverlayText_Create(0);CityFacA_SharedRes_Create(0);CityFacA_EquipPreview_Create(g_CityFacA_SharedFacilityCtx,1);CityFacA_SharedRes_EnsureSlot(6);
 config=*(const CityFacA_Config_02126340 *)((unsigned int)g_CityFacA_ElemSynthListCfg);CityFacA_ItemList_Create(g_CityFacA_SharedFacilityCtx,&config,1,1,0);CityFacA_CustomShopRequestRedraw();
 r=*(CityFacA_Resource_02126340 **)(p+3);surface=r->table->surface(r);if(surface){r=*(CityFacA_Resource_02126340 **)(p+3);text=r->table->text(r,0);TextLayer_DrawControlStr(surface,text,11,32,2);
 }
 CityFacA_ElemSynthSetState(p,0);return p;
}
