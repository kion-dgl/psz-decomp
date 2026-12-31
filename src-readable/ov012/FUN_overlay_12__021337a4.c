// FUN_overlay_12__021337a4 - readable. matched: src/ov012/FUN_overlay_12__021337a4.c
/* Populate a lightweight player profile proxy from save data for equip-requirement checks. */
#define OV_SELF_021337A4
#include "psz_ov012_c.h"

void *CityFacC_ShopInfoWin_InitPlayerProxy(unsigned char *self, unsigned char *source, int owner)
{
    *OV012C_U32PTR(self)=((unsigned int)g_PlayerProfileVtableV4);
    TextTag_CopyNarrow(self+4,source);
    TextTag_CopyNarrow(self+20,source+16);
    self[36]=*OV012C_S8PTR((source+32));
    self[37]=*OV012C_S8PTR((source+33));
    self[38]=*OV012C_S8PTR((source+34));
    self[39]=*OV012C_S8PTR((source+35));
    *(Bytes8 *)(self+40)=*(Bytes8 *)(source+36);
    *(Words14 *)(self+48)=*(Words14 *)(source+44);
    *OV012C_S32PTR((self+104))=owner;
    return self;
}
