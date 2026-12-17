// FUN_overlay_12__0212d570 - readable. matched: src/ov012/FUN_overlay_12__0212d570.c
/* Compute completion percentage (clamped to 100) and draw its badge. */
#define OV_SELF_0212D570
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawPercentBadge(void *ctx, int total, int current, int style) {
    int percent;
    if(total==0)percent=0;
    else percent=current*100/total;
    if(percent>100)percent=100;
    CityFacB_CatalogUi_DrawCounterBadge(ctx,percent,style);
}
