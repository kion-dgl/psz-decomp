// FUN_overlay_12__02121458 - readable. matched: src/ov012/FUN_overlay_12__02121458.c
/* Submit the four hub facility menu option sprites to the sub-HUD. */
#define OV_SELF_02121458
#include "psz_ov012_a.h"

void CityFacA_HubDrawMenuSprites(struct CityFacA_S_1458_02121458 *p) {
    struct CityFacA_D_1458_02121458 d;
    int i;
    if (p->enabled) {
        d.a = 0; d.b = 0; d.c = 0;
        (OV012A_VOL_PTR(struct CityFacA_D_1458_02121458, &d))->a = 0;
        (OV012A_VOL_PTR(struct CityFacA_D_1458_02121458, &d))->b = 0;
        (OV012A_VOL_PTR(struct CityFacA_D_1458_02121458, &d))->c = 0;
        d.x = 0;
        d.y = 0;
        d.x = 5 << 12;
        for (i = 0; i < 4; i++) {
            d.y = (i * 17 + 27) << 12;
            if (p->disabled[i]) {
                d.a = 2;
                SubHudSprite_Submit(&d, p->res1);
            } else if (i == p->sel) {
                d.a = 1;
                SubHudSprite_Submit(&d, p->res1);
            } else {
                d.a = 0;
                SubHudSprite_Submit(&d, p->res1);
            }
        }
        d.x = 0;
        d.y = 5 << 12;
        d.a = 7;
        SubHudSprite_Submit(&d, p->res2);
    }
}
