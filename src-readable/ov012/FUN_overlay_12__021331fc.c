// FUN_overlay_12__021331fc - readable. matched: src/ov012/FUN_overlay_12__021331fc.c
/* Compare two technique disc item entries by embedded technique level for tie-breaking. */
#define OV_SELF_021331FC
#include "psz_ov012_c.h"

int CityFacC_ShopList_CompareTechLevel(void *unused_ctx, unsigned char *first_val, unsigned char *second_val)
{
    if(first_val[0]==3 && first_val[1]==1)return ((*OV012C_S32PTR((first_val+4))&0x3fc000)>>14)>((*OV012C_S32PTR((second_val+4))&0x3fc000)>>14);
    return 0;
}
