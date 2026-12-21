// FUN_overlay_12__02126bc8 - readable. matched: src/ov012/FUN_overlay_12__02126bc8.c
/* Format the selected Element item's full name into the shared output buffer. */
#define OV_SELF_02126BC8
#define OV012A_V_ITEMNAME_FORMATFULL_1
#include "psz_ov012_a.h"

void *CityFacA_ElemSynthFormatElemName(int *p) {void *item;if(p[5]>=0){char *player=EquipBag_GetInstance();item=G8ActionMgr_LookupEntry(player+16,p[5]);if(EquipItem_IsEmpty(item))return 0;if(ItemName_FormatFull(OV_VPTR(g_CityFacA_ElemSynthMatNameBuf),item,0))return OV_VPTR(g_CityFacA_ElemSynthMatNameBuf);}return 0;}
