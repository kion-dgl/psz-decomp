// FUN_overlay_4__02129f10 - readable. matched: src/ov004/FUN_overlay_4__02129f10.c
/* Initialize all player, enemy, warp, and portal marker descriptor arrays. */
#define OV_SELF_02129F10
#include "psz_ov004.h"

void *FieldHud_MinimapResetAllSlots(char *self) {
    char *p;
    int i;
    int z;
    vec16_zero(self + 4);
    z = 0;
    OV_S32_AT(self, 20) = z;
    p = self + 24;
    do {
        vec16_zero(p);
        OV_S32_AT(p, 16) = z;
        p += 20;
    } while (p < self + 104);
    {
        char *p2 = self + 104;
        int z2 = 0;
        do {
            vec16_zero(p2);
            OV_S32_AT(p2, 16) = z2;
            p2 += 20;
        } while (p2 < self + 264);
    }
    {
        char *p3 = self + 264;
        int z3 = 0;
        do {
            vec16_zero(p3);
            OV_S32_AT(p3, 16) = z3;
            p3 += 20;
        } while (p3 < self + 764);
    }
    vec16_zero(self + 764);
    OV_S32_AT(self, 780) = 0;
    OV_S32_AT(self, 0) = 0;
    OV_S32_AT(self, 796) = 0;
    G10_IconApplyDefaults(self + 764);
    OV_S32_AT(self, 780) = 0;
    for (i = 0; i < 4; i++) {
        G10_IconApplyDefaults(self + 24 + i * 20);
        OV_S32_AT(self + 40, i * 20) = 0;
        self[792 + i] = 0;
    }
    for (i = 0; i < 8; i++) {
        G10_IconApplyDefaults(self + 104 + i * 20);
        OV_S32_AT(self + 120, i * 20) = 0;
    }
    for (i = 0; i < 25; i++) {
        G10_IconApplyDefaults(self + 264 + i * 20);
        OV_S32_AT(self + 280, i * 20) = 0;
    }
    OV_S32_AT(self, 788) = 0;
    OV_S32_AT(self, 784) = OV_S32_AT(self, 788);
    return self;
}
