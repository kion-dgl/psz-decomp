// FUN_overlay_12__02126fd8 - readable. matched: src/ov012/FUN_overlay_12__02126fd8.c
/* Construct the Weapon Fortification shop UI and acquire shared sub-widgets. */
#define OV_SELF_02126FD8
#define OV012A_V_CITYFACA_OVERLAYTEXT_CREATE_1
#define OV012A_V_CITYFACA_ITEMLIST_CREATE_1
#include "psz_ov012_a.h"

void *CityFacA_FortifyCtor(unsigned *p, CityFacA_Resource_02126FD8 *resource){CityFacA_Config_02126FD8 config;CityFacA_Resource_02126FD8 *r;void *surface;char *text;
 p[0]=((unsigned int)g_CityFacA_FortifyVtbl);p[1]=0;p[2]=0;*(CityFacA_Resource_02126FD8 **)(p+3)=resource;p[4]=0;p[5]=-1;p[6]=-1;p[7]=0;p[8]=0;p[9]=0;g_CityFacA_FortifyInstance=p;
 CityFacA_OverlayText_Create(0);CityFacA_SharedRes_Create(0);CityFacA_EquipPreview_Create(g_CityFacA_SharedFacilityCtx,1);CityFacA_SharedRes_EnsureSlot(6);
 config=*(const CityFacA_Config_02126FD8 *)((unsigned int)g_CityFacA_FortifyListCfg);CityFacA_ItemList_Create(g_CityFacA_SharedFacilityCtx,&config,1,1,0);CityFacA_CustomShopRequestRedraw();
 r=*(CityFacA_Resource_02126FD8 **)(p+3);surface=r->table->surface(r);if(surface){r=*(CityFacA_Resource_02126FD8 **)(p+3);text=r->table->text(r,1);TextLayer_DrawControlStr(surface,text,11,32,2);
 TextBoxCanvas_FillSurfaceRect(surface,18,177,210,10);}
 CityFacA_FortifySetState(p,0);return p;
}
