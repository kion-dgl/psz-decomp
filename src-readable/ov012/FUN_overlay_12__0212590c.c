// FUN_overlay_12__0212590c - readable. matched: src/ov012/FUN_overlay_12__0212590c.c
/* Grant the matched password reward item to the player's inventory. */
#define OV_SELF_0212590C
#define OV012A_V_G_CITYFACA_PASSWORDREWARDS_1
#include "psz_ov012_a.h"

void CityFacA_PassMachineGrantReward(char *s){CityFacA_Item_0212590C item;char *manager;if(CityFacA_PassMachineHasRewardSpace(s)){manager=EquipBag_GetInstance();item=((CityFacA_Item_0212590C *)((unsigned int)g_CityFacA_PasswordRewards + 0u))[OV012A_DEREF_S32(s+64)];CityFacA_RewardExt_SetModFlag(8,1);ItemDesc_ApplyExtraMod(&item,0);CityFacA_RewardExt_ApplyMod();G8Inventory_AddItem(manager+16,&item,0);CityFacA_PassMachineMarkRedeemed(s);}}
