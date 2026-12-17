// FUN_overlay_12__021279a8 - readable. matched: src/ov012/FUN_overlay_12__021279a8.c
/* Unload custom shop message bank, release 2D handles, and destroy BG wrappers. */
#define OV_SELF_021279A8
#include "psz_ov012_a.h"

void *CityFacA_CustomShopResDtor(char *self){void *manager;CityFacA_Text_021279A8 *text;
 OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_CustomShopResVtbl);manager=Gp2_MsgMgrGetInstance();if(manager&&OV012A_DEREF_S32(self+4)>=0){MsgMgr_UnloadBank(manager,OV012A_DEREF_S32(self+4));OV012A_DEREF_S32(self+4)=-1;}
 text=*(CityFacA_Text_021279A8 **)(self+16);if(text){if(text)text->table->destroy(text);*(CityFacA_Text_021279A8 **)(self+16)=0;}
 CityFacA_CustomShopResRelease(self);crt_destroy_array(self+20,2,4,UiV6_TouchMenuBaseDtor);return self;
}
