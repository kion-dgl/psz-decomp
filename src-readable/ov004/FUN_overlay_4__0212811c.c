// FUN_overlay_4__0212811c - readable. matched: src/ov004/FUN_overlay_4__0212811c.c
/* Release both technique menu text canvases and all three 2D resource handles. */
#define OV_SELF_0212811C
#include "psz_ov004.h"

void *FieldHud_TechMenuDtor(char *self)
{
    int i;
    void *p=OV_VPTR_AT(self, 0);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 0)=0;
    }
    p=OV_VPTR_AT(self, 4);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 4)=0;
    }
    for (i=0; i<3; i++) G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self+28+4*i);
    return self;
}
