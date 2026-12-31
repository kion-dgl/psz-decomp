// FUN_overlay_12__02120d98 - readable. matched: src/ov012/FUN_overlay_12__02120d98.c
/* Enable sub-screen BG3 and load the hub sub-screen background graphic. */
#define OV_SELF_02120D98
#include "psz_ov012_a.h"

void CityFacA_HubBgSetupSub(char *p) {unsigned int bits=(OV012A_REG_DISPCNT_SUB&0x1f00)>>8;OV012A_REG_DISPCNT_SUB=(OV012A_REG_DISPCNT_SUB&0xffffe0ff)|((bits|8)<<8);OV012A_REG_BG3CNT_SUB=(OV012A_REG_BG3CNT_SUB&0x43)|0x190;G2dBgLayer_LoadSync(p+8,OV_VPTR((unsigned int)g_CityFacA_HubSubBgPath),7,1,4);}
