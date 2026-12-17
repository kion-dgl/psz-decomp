// FUN_overlay_12__02122d80 - readable. matched: src/ov012/FUN_overlay_12__02122d80.c
/* Release all allocated page and key-grid buffers in the soft-keyboard layout. */
#define OV_SELF_02122D80
#define OV012A_V_CITYFACA_KEYGRIDFREE_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
CityFacA_Container_02122D80 *CityFacA_SoftKbdLayoutDtor(CityFacA_Container_02122D80 *self) {
    for (int i = 0; i < 6; i++) {
        if (OV012A_IS_NZ(self->items[i])) {
            delete self->items[i];
            self->items[i] = 0;
        }
        for (int j = 0; j < 4; j++) {
            if (OV012A_IS_NZ(self->subs[i][j])) {
                delete self->subs[i][j];
                self->subs[i][j] = 0;
            }
        }
    }
    return self;
}
#ifdef __cplusplus
}
#endif
