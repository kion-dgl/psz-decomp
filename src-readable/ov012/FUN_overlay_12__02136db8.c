// FUN_overlay_12__02136db8 - readable. matched: src/ov012/FUN_overlay_12__02136db8.c
/* Poll page-switch input and render the active item stat page (0=stats, 1=resist, 2=extra). */
#define OV_SELF_02136DB8
#include "psz_ov012_c.h"

int CityFacC_ItemStat_UpdateAndRender(unsigned char *ctx)
{
    if(ctx[317]==17)return 0;
    CityFacC_ItemStat_PollPageSwitch(ctx);
    CityFacC_ItemStat_DrawPageTabs(ctx);
    switch(*OV012C_S32PTR((ctx+356))) {
        case 0:
        CityFacC_ItemStat_DrawPage0Stats(ctx);
        break;
        case 1:
        CityFacC_ItemStat_DrawPage1Resists(ctx);
        break;
        case 2:
        CityFacC_ItemStat_DrawPage2Extra(ctx);
        break;
    }
    return 1;
}
