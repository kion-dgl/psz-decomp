// FUN_overlay_12__02135e68 - readable. matched: src/ov012/FUN_overlay_12__02135e68.c
/* Store a control flag word at offset 0x84 of the active shop list panel. */
#define OV_SELF_02135E68
#include "psz_ov012_c.h"

unsigned int CityFacC_PhotonColl_SetListFlag(unsigned int value)
{
    char *cur_object=g_CityFacC_ShopListInst;
    if(cur_object) *OV012C_U32PTR((cur_object+ 132))=value;
    return value;
}
