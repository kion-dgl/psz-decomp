// FUN_overlay_12__021231e4 - readable. matched: src/ov012/FUN_overlay_12__021231e4.c
/* Teardown the soft-keyboard manager, release graphics, and free child objects. */
#define OV_SELF_021231E4
#define OV012A_V_CRT_DESTROY_ARRAY_2
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
char *CityFacA_SoftKbdDtor(char *self) {
    unsigned m = OV012A_DEREF_U32(self);
    enum CityFacA_Flag_021231E4 flag = F0;
    if (m <= 3) { if ((1U << m) & 11) flag = F1; }
    if (flag == F0) {
        if (OV012A_IS_NZ(OV012A_DEREF_VPTR(self + 140))) {
            psz_delete_buf(OV012A_DEREF_VPTR(self + 140));
            OV012A_DEREF_VPTR(self + 140) = 0;
        }
    } else {
        if (OV012A_IS_NZ(OV012A_DEREF_VPTR(self + 136))) {
            psz_delete_buf(OV012A_DEREF_VPTR(self + 136));
            OV012A_DEREF_VPTR(self + 136) = 0;
        }
    }
    if (OV012A_IS_NZ(*(CityFacA_Child1_021231E4 **)(self + 8))) {
        delete *(CityFacA_Child1_021231E4 **)(self + 8);
        *(CityFacA_Child1_021231E4 **)(self + 8) = 0;
    }
    if (OV012A_IS_NZ(*(CityFacA_Child2_021231E4 **)(self + 256))) {
        delete *(CityFacA_Child2_021231E4 **)(self + 256);
        *(CityFacA_Child2_021231E4 **)(self + 256) = 0;
    }
    CityFacA_SoftKbdUnloadAssets(self);
    PaletteFade_NullCallback(self + 176);
    UiV6_TouchMenuBaseDtor(self + 172);
    crt_destroy_array(self + 96, 2, 0x14, CityFacA_SoftKbdExt_CursorDtorNoFree);
    CityFacA_KeyGridFree(self + 84);
    crt_destroy_array(self + 12, 2, 0x18, CityFacA_SoftKbdExt_PageSlotDtor);
    return self;
}
#ifdef __cplusplus
}
#endif
