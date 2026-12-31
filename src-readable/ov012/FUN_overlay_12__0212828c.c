// FUN_overlay_12__0212828c - readable. matched: src/ov012/FUN_overlay_12__0212828c.c
/* Submit the four Storage facility menu button sprites and mode banner. */
#define OV_SELF_0212828C
#include "psz_ov012_b.h"

void CityFacB_DialogCanvas_DrawMenuButtons(void *unused, int *ctx, int selected, int mode) {
    struct D_828c sprite;
    int i;
    sprite.a = 0; sprite.b = 0; sprite.c = 0;
    OV012B_VOL_PTR(struct D_828c, sprite)->a = 0;
    OV012B_VOL_PTR(struct D_828c, sprite)->b = 0;
    OV012B_VOL_PTR(struct D_828c, sprite)->c = 0;
    sprite.x = 0;
    sprite.y = 0;
    sprite.x = 5 << 12;
    for (i = 0; i < 4; i++) {
        sprite.y = (i * 17 + 27) << 12;
        if (i == selected) {
            sprite.a = 1;
            SubHudSprite_Submit(&sprite, ctx[2]);
        } else {
            sprite.a = 0;
            SubHudSprite_Submit(&sprite, ctx[2]);
        }
    }
    sprite.x = 0;
    sprite.y = 5 << 12;
    sprite.a = (mode == 0) ? 9 : 8;
    SubHudSprite_Submit(&sprite, ctx[3]);
}
