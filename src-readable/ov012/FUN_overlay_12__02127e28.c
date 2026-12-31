// FUN_overlay_12__02127e28 - readable. matched: src/ov012/FUN_overlay_12__02127e28.c
/* Submit the two Custom Shop menu option sprites and header banner. */
#define OV_SELF_02127E28
#include "psz_ov012_b.h"

void CityFacB_CustomMenu_DrawButtons(int *ctx) {
    struct D { unsigned short a, b, c, pad; int x, y; } d;
    int i;
    d.a = 0; d.b = 0; d.c = 0;
    d.a = 0; d.b = 0; d.c = 0;
    d.x = 0; d.y = 0;
    d.x = 20480;
    for (i = 0; i < 2; i++) {
        d.y = (i * 17 + 27) << 12;
        if (i == ctx[3]) {
            d.a = 1;
            SubHudSprite_Submit(&d, ctx[7]);
        } else {
            d.a = 0;
            SubHudSprite_Submit(&d, ctx[7]);
        }
    }
    d.x = 0;
    d.y = 20480;
    d.a = 2;
    SubHudSprite_Submit(&d, ctx[8]);
}
