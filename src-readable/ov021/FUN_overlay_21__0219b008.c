// FUN_overlay_21__0219b008 - readable. matched: src/ov021/FUN_overlay_21__0219b008.c
/* Dispatch the active tentacle state transition, tick it, and update its curve. */
#define OV_SELF_0219B008
#include "psz_ov021.h"

void BossOctoDiablo_TentacleUpdate(char *self) {
    void *sub;

    if (OV_S32_AT(self, 0xc) == 0) {
        switch (OV_S32_AT(self, 0x18)) {
        case 0:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0x8c);
            break;
        case 1:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0x90);
            break;
        case 2:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0x94);
            break;
        case 5:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0x98);
            break;
        case 6:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0x9c);
            break;
        case 7:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xa0);
            break;
        case 8:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xa4);
            break;
        case 9:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xa8);
            break;
        case 10:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xac);
            break;
        case 11:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xb0);
            break;
        case 3:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xb4);
            break;
        case 12:
            OV_VPTR_AT(self, 0x88) = OV_VPTR_AT(self, 0xb8);
            break;
        case 4:
        default:
            OV_VPTR_AT(self, 0x88) = 0;
            break;
        }
        OV_S32_AT(self, 0x14) = OV_S32_AT(self, 0x18);
    }

    sub = OV_VPTR_AT(self, 0x88);
    if (sub && OV_S32_AT(self, 0x80) == 0) {
        if (OV_S32_AT(self, 0xc) == 0) {
            OV021_CALL_VT_SLOT(sub, 2);
            OV_S32_AT(self, 0xc) = 1;
        }
        if (OV_S32_AT(self, 0xc) == 1) {
            if (OV_S32_AT(self, 0x18) != OV_S32_AT(self, 0x14))
                OV_S32_AT(self, 0xc) = 2;
            else {
                sub = OV_VPTR_AT(self, 0x88);
                OV021_CALL_VT_SLOT(sub, 3);
            }
        }
        if (OV_S32_AT(self, 0xc) == 2) {
            sub = OV_VPTR_AT(self, 0x88);
            OV021_CALL_VT_SLOT(sub, 4);
            OV_S32_AT(self, 0xc) = 0;
        }
        BossOctoDiablo_TentacleUpdateCurve(self);
    }
}
