// FUN_overlay_12__02130000 - readable. matched: src/ov012/FUN_overlay_12__02130000.c
/* Draw the item catalog header tab sprite positioned for upper or lower list mode. */
#define OV_SELF_02130000
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_DrawHeaderTab(int *obj)
{
    int temp_buf[4];
    vec16_zero(temp_buf);
    G10_IconApplyDefaults(temp_buf);
    temp_buf[2]=0;
    temp_buf[3]=(obj[17]==1&&obj[18]==1)?0xc5000:0x5000;
    *OV012C_S16PTR(temp_buf)=3;
    SubHudSprite_Submit(temp_buf,CityFacC_SpriteMgr_GetHandle(4));
}
