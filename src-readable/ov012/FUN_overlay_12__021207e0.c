// FUN_overlay_12__021207e0 - readable. matched: src/ov012/FUN_overlay_12__021207e0.c
/* Enable main and sub display BG planes and load guild counter BG resources. */
#define OV_SELF_021207E0
#define OV012A_V_G2_SETVISIBLEPLANEMASK_1
#include "psz_ov012_a.h"

void CityFacA_GuildBgSetupLayers(unsigned char *self){OvVu16 *bg=OV_REG_BG3CNT_MAIN;OvVu32 *display=OV012A_REG_DISPCNT_SUB_PTR;unsigned int layers,word;G2_SetVisiblePlaneMask(2);CityFacA_SetMainBg1Control(0,0,2,2,0);G2_SetVisiblePlaneMask(8);*bg=(*bg&0x43)|0x194;G2dBgLayer_LoadSync(self,OV_VPTR((unsigned int)g_CityFacA_GuildMainBgPath),3,1,5);layers=(*display&0x1f00)>>8;word=*display&0xffffe0ff;*display=word|((layers|8)<<8);CityFacA_SetSubBg3Control(0,1,1,4);G2dBgLayer_LoadSync(self+4,OV_VPTR((unsigned int)g_CityFacA_GuildSubBgPath),7,1,4);}
