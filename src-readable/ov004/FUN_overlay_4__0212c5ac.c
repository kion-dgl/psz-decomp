// FUN_overlay_4__0212c5ac - readable. matched: src/ov004/FUN_overlay_4__0212c5ac.c
/* Tear down the party menu sub-overlay, 2D resource, text canvas, and BG layer. */
#define OV_SELF_0212C5AC
#include "psz_ov004.h"

void *FieldHud_PartyMenuDtor(char *self)
{
    void *p;
    SubHudOverlay_Destroy();
    if (BgLayer_IsLoaded(OV_VPTR_AT(self, 4)))G2dBgLayer_ClearVramIfReady(OV_VPTR_AT(self, 4));
    if (OV_S32_AT(self, 8)!=-1)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self+8);
    p=OV_VPTR_AT(self, 0);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 0)=0;
    }
    p=OV_VPTR_AT(self, 4);
    if (p) {
        if (p) {
            UiV6_TouchMenuBaseDtor(p);
            psz_delete(p);
        }
        OV_VPTR_AT(self, 4)=0;
    }
    return self;
}
