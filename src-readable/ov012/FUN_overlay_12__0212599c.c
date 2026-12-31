// FUN_overlay_12__0212599c - readable. matched: src/ov012/FUN_overlay_12__0212599c.c
/* Check whether the matched password reward is a stackable quantity item. */
#define OV_SELF_0212599C
#define OV012A_V_EQUIPITEM_ISEMPTY_1
#define OV012A_V_ITEMSLOT_HASQUANTITY_1
#include "psz_ov012_a.h"

int CityFacA_PassMachineIsStackReward(int *p) {int i=p[16];if(i>=0 && i<20){void *r=g_CityFacA_PasswordRewards+i*16;if(EquipItem_IsEmpty(r))return 0;if(ItemSlot_HasQuantity(r))return 1;}return 0;}
