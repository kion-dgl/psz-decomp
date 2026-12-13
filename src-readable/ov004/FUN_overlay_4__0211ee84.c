// FUN_overlay_4__0211ee84 - readable. matched: src/ov004/FUN_overlay_4__0211ee84.c
/* Destroy the party status bar display and its three embedded member slots. */
#define OV_SELF_0211EE84
#include "psz_ov004.h"

void *FieldHud_PartyBarDtor(char *self)
{
    void *p;
    OV_VPTR_AT(self, 0)=g_FieldHud_PartyBarVtable;
    TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 136), 0);
    p=OV_VPTR_AT(self, 136);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 136)=0;
    }
    crt_destroy_array(self+4, 3, 44, FieldHud_PartyBarSlotDtor);
    return self;
}
