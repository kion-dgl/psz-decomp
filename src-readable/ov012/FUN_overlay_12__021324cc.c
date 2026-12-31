// FUN_overlay_12__021324cc - readable. matched: src/ov012/FUN_overlay_12__021324cc.c
/* Initialize a 100-entry shop list tab buffer by clearing all item and metadata slots. */
#define OV_SELF_021324CC
#include "psz_ov012_c.h"

char *CityFacC_ShopList_InitTabBuffer(char *obj)
{
    char *cursor=obj,*end=obj+4000;
    do {
        BattleItemEntry_Clear(cursor);
        CityFacC_ShopList_ResetAuxData(cursor+16);
        cursor+=40;
    } while(cursor<end);
    *OV012C_S32PTR((obj+4000))=0;
    *OV012C_S32PTR((obj+4004))=0;
    *OV012C_S32PTR((obj+4008))=0;
    return obj;
}
