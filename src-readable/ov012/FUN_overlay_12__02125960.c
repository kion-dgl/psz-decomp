// FUN_overlay_12__02125960 - readable. matched: src/ov012/FUN_overlay_12__02125960.c
/* Format the matched password reward item name into the shared string buffer. */
#define OV_SELF_02125960
#define OV012A_V_EQUIPITEM_ISEMPTY_1
#include "psz_ov012_a.h"

void *CityFacA_PassMachineFormatReward(int *p) {int i=p[16];if(i>=0 && i<20){void *r=g_CityFacA_PasswordRewards+i*16;if(EquipItem_IsEmpty(r))return 0;if(ItemName_FormatFull(g_CityFacA_PassRewardNameBuf,r,0))return g_CityFacA_PassRewardNameBuf;}return 0;}
