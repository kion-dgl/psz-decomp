// FUN_overlay_12__0212133c - readable. matched: src/ov012/FUN_overlay_12__0212133c.c
/* Allocate and initialize the hub sub-panel controllers and display helpers. */
#define OV_SELF_0212133C
#include "psz_ov012_a.h"

void CityFacA_HubInitSubPanels(char *s){void *p;switch(OV012A_DEREF_S32(s+24)){case 0:p=psz_new(56);if(p)p=CityFacA_HubExt_PanelCtor(p,1);OV012A_DEREF_VPTR(s+12)=p;break;case 1:p=psz_new(56);if(p)p=CityFacA_HubExt_PanelCtor(p,0);OV012A_DEREF_VPTR(s+12)=p;break;case 2:CityFacA_HubExt_EnsureSubMgr(g_CityFacA_SharedFacilityCtx);break;case 3:CityFacA_HubExt_EnsureBanner(g_CityFacA_SharedFacilityCtx);break;}}
