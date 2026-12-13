// FUN_overlay_12__0212601c - readable. matched: src/ov012/FUN_overlay_12__0212601c.c
/* Submit the dialog box frame and option highlight sprites. */
#define OV_SELF_0212601C
#include "psz_ov012_a.h"

void CityFacA_DialogBoxDrawSprites(int *p) {
    struct CityFacA_Draw_0212601C d;
    int handle;

    d.a = 0;
    d.b = 0;
    d.c = 0;
    (OV012A_VOL_PTR(struct CityFacA_Draw_0212601C, &d))->a = 0;
    (OV012A_VOL_PTR(struct CityFacA_Draw_0212601C, &d))->b = 0;
    (OV012A_VOL_PTR(struct CityFacA_Draw_0212601C, &d))->c = 0;
    d.y = 0;
    d.x = 0;
    handle = p[89];
    if (OV012A_IS_NZ(p[16])) {
        d.x = 0x29 << 12;
        if (p[16] == 1)
            d.y = 0x79 << 12;
        else if (p[16] == 2)
            d.y = (g_CityFacA_DialogLayoutCfg[p[22] + 2] - 1) << 12;
        else
            d.y = (g_CityFacA_DialogLayoutCfg[p[22]] - 1) << 12;
        d.a = (OV_PTR(unsigned short *, p))[180];
        SubHudSprite_Submit(&d, handle);
    }
    d.x = 0x28 << 12;
    d.y = 0x31 << 12;
    d.a = (OV_PTR(unsigned short *, p))[181];
    SubHudSprite_Submit(&d, handle);
}
