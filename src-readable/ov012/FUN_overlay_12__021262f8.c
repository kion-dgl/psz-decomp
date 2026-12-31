// FUN_overlay_12__021262f8 - readable. matched: src/ov012/FUN_overlay_12__021262f8.c
/* Set the redraw request flag on the shared custom shop display object. */
#define OV_SELF_021262F8
#define OV012A_V_G_CITYFACA_CUSTOMSHOPDISPOBJ_2
#include "psz_ov012_a.h"

unsigned int CityFacA_CustomShopRequestRedraw(void) { char *object=*(char **)((unsigned int)g_CityFacA_CustomShopDispObj); if(object) { OV012A_DEREF_U32(object+ 140)=1; return 1; } return ((unsigned int)g_CityFacA_CustomShopDispObj); }
