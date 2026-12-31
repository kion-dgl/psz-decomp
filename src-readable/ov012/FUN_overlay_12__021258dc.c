// FUN_overlay_12__021258dc - readable. matched: src/ov012/FUN_overlay_12__021258dc.c
/* Check whether the player's inventory has space for the matched password reward. */
#define OV_SELF_021258DC
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#include "psz_ov012_a.h"

int CityFacA_PassMachineHasRewardSpace(int *p) {if(p[16]>=0&&p[16]<20) {void *player=EquipBag_GetInstance();if(ItemBag_HasItem(OV_CPTR(player)+16,g_CityFacA_PasswordRewards+p[16]*16))return 1;}return 0;}
