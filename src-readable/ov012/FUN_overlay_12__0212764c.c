// FUN_overlay_12__0212764c - readable. matched: src/ov012/FUN_overlay_12__0212764c.c
/* Format the selected weapon's full name into the fortification output buffer. */
#define OV_SELF_0212764C
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#include "psz_ov012_a.h"

void *CityFacA_FortifyFormatWeaponName(int *p) {if(p[5]>=0) {void *player=EquipBag_GetInstance();void *item=G8ActionMgr_LookupEntry(OV_CPTR(player)+16,p[5]);if(ItemName_FormatFull(OV_VPTR(g_CityFacA_FortifyWepNameBuf),item,0))return OV_VPTR(g_CityFacA_FortifyWepNameBuf);}return 0;}
