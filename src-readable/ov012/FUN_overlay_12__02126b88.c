// FUN_overlay_12__02126b88 - readable. matched: src/ov012/FUN_overlay_12__02126b88.c
/* Format the selected target weapon's full name into the shared output buffer. */
#define OV_SELF_02126B88
#define OV012A_V_ITEMNAME_FORMATFULL_1
#include "psz_ov012_a.h"

void *CityFacA_ElemSynthFormatWeaponName(int *p) {void *item;if(p[4]>=0){char *player=EquipBag_GetInstance();item=G8ActionMgr_LookupEntry(player+16,p[4]);if(EquipItem_IsEmpty(item))return 0;if(ItemName_FormatFull(OV_VPTR(g_CityFacA_ElemSynthWepNameBuf),item,0))return OV_VPTR(g_CityFacA_ElemSynthWepNameBuf);}return 0;}
