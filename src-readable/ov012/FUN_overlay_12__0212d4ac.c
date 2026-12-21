// FUN_overlay_12__0212d4ac - readable. matched: src/ov012/FUN_overlay_12__0212d4ac.c
/* Compute thumb position and submit scrollbar sprite primitives. */
#define OV_SELF_0212D4AC
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawScrollbarCore(int start, int end, int x, int *scroll) {
    /* note: declaration order preserved for stack layout */
    Draw sprite;
    int count;
    int page;
    int span;
    int selection;
    int step;
    count = scroll[0];
    page = scroll[1];
    selection = scroll[3];
    if (count > page) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x = x;
        span = count - page;
        step = (end - start) / span;
        sprite.a = 78;
        if (span <= selection)
            sprite.y = end;
        else
            sprite.y = start + step * selection;
        SubHudSprite_Submit(&sprite, CityFac_GfxBank_GetHandle(0));
        sprite.a = 11;
        sprite.y = start;
        SubHudSprite_Submit(&sprite, CityFac_GfxBank_GetHandle(4));
    }
}
