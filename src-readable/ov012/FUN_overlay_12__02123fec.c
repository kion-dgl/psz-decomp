// FUN_overlay_12__02123fec - readable. matched: src/ov012/FUN_overlay_12__02123fec.c
/* Clear text surface, reset fade state, and release soft-keyboard 2D resources. */
#define OV_SELF_02123FEC
#define OV012A_V_G2_GETBG0CHARPTR_1
#define OV012A_V_G2_GETBG0SCRPTR_1
#define OV012A_V_AT1_MI_CPUFILLFAST_2
#define OV012A_ARM_AT1_MI_CPUFILLFAST
#include "psz_ov012_a.h"

void CityFacA_SoftKbdUnloadAssets(CityFacA_State_02123FEC *self) {
    int i;
    TextBoxCanvas_ClearSurface(self->obj, 0);
    PaletteFade_Reset(self->obj);
    for (i = 0; i < 4; i++) {
        if (self->slots[i] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &self->slots[i]);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        unsigned char *p = self->ctx;
        int n = OV012A_VOL_DEREF_S32(p + 80);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(p), n);
    }
    {
        unsigned char *p = self->ctx;
        int n = OV012A_VOL_DEREF_S32(p + 84);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(p), n);
    }
}
