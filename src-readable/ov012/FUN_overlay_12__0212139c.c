// FUN_overlay_12__0212139c - readable. matched: src/ov012/FUN_overlay_12__0212139c.c
/* Update active hub sub-panels and query their completion state. */
#define OV_SELF_0212139C
#include "psz_ov012_a.h"

int CityFacA_HubUpdateSubPanels(char *self) {
    void *child;
    int result;
    switch (OV012A_DEREF_U32(self + 24)) {
    case 0:
    case 1:
        child = OV012A_DEREF_VPTR(self + 12);
        if (child) {
            result = CityFacA_HubExt_PanelUpdate(child);
            if (result) {
                child = OV012A_DEREF_VPTR(self + 12);
                if (child) {
                    if (child) OV012A_VCALL_DTOR1_U32(child);
                    OV012A_DEREF_VPTR(self + 12) = 0;
                }
            }
            return result;
        }
        return 1;
    case 2:
        if (OV012A_IS_NZ((g_CityFacA_HubPanelSlot0 == 0 ? CityFacA_E1_0212139C : CityFacA_E0_0212139C))) return 1;
        return 0;
    case 3:
        if (OV012A_IS_NZ((g_CityFacA_HubPanelSlot1 == 0 ? CityFacA_E1_0212139C : CityFacA_E0_0212139C))) return 1;
        return 0;
    default:
        return 1;
    }
}
