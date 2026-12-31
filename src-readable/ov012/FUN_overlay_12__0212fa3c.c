// FUN_overlay_12__0212fa3c - readable. matched: src/ov012/FUN_overlay_12__0212fa3c.c
/* Destroy the item catalog viewer and free its heap allocation. */
#define OV_SELF_0212FA3C
#include "psz_ov012_c.h"

void *CityFacC_ItemCatalog_DelDtor(int *self)
{
    int *cur_child;self[0]=(int)g_CityFacC_ItemCatalogVtable;
    if(self[17]==1){CityFacC_ItemCatalog_Exit3DPreview(self);if(!self[18])CityFacC_ShopInfoWin_DestroyGlobal();}
    if(self[39]){psz_delete_buf(OV_VPTR(self[39]));self[39]=0;}
    CityFacC_TextCanvas_Clear();cur_child=OV012C_S32PTR(self[53]);
    if(cur_child){OV012C_VCALL2_U32(cur_child);self[53]=0;}
    CityFacC_FacTask_DtorB(self);psz_free_secondary(self);return self;
}
