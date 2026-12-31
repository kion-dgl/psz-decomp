// FUN_overlay_12__021233ec - readable. matched: src/ov012/FUN_overlay_12__021233ec.c
/* Update animations and render the soft-keyboard sprites and text canvas. */
#define OV_SELF_021233EC
#include "psz_ov012_a.h"

int CityFacA_SoftKbdRenderFrame(char *self) {
    if (((OV012A_IS_NZ(OV012A_DEREF_U32(self + 168))) ? CityFacA_E1_021233EC : CityFacA_E0_021233EC) == 0) {
        switch (OV012A_DEREF_U32(self + 164)) {
        case 1: {
            int wide = 0;
            if (OV012A_DEREF_U32(self) <= 3 && ((1U << OV012A_DEREF_U32(self)) & 11))
                wide = 1;
            if (wide == 0) {
                int index = OV012A_DEREF_S16(self + 162);
                if (index >= 0 && index < OV012A_DEREF_S32(self + 144)) {
                    (*OV_PTR(unsigned char **, self + 140))[index] = (unsigned char)OV012A_DEREF_U16(self + 160);
                    if (OV012A_DEREF_U16(self + 160))
                        OV012A_DEREF_S16(self + 162) = (short)(OV012A_DEREF_S16(self + 162) + 1);
                }
            } else {
                int index = OV012A_DEREF_S16(self + 162);
                if (index >= 0 && index < OV012A_DEREF_S32(self + 144)) {
                    (*OV_PTR(unsigned short **, self + 136))[index] = OV012A_DEREF_U16(self + 160);
                    if (OV012A_DEREF_U16(self + 160))
                        OV012A_DEREF_S16(self + 162) = (short)(OV012A_DEREF_S16(self + 162) + 1);
                }
            }
            break;
        }
        case 2:
            OV012A_DEREF_U32(self + 168) = 1;
            break;
        case 3:
            OV012A_DEREF_U32(self + 168) = 2;
            break;
        }
    }
    CityFacA_SoftKbdDrawKeysAndText(self);
    OV012A_DEREF_U32(self + 164) = 0;
    if (((OV012A_IS_NZ(OV012A_DEREF_U32(self + 168))) ? CityFacA_E1_021233EC : CityFacA_E0_021233EC) == 0)
        return 1;
    return 0;
}
