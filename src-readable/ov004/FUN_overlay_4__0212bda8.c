// FUN_overlay_4__0212bda8 - readable. matched: src/ov004/FUN_overlay_4__0212bda8.c
/* Release the quest info 2D resource handle and destroy both text canvases. */
#define OV_SELF_0212BDA8
#include "psz_ov004.h"

void *FieldHud_QuestInfoDtor(char *self)
{
    void *p;
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self+28);
    p=OV_VPTR_AT(self, 0);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 0)=0;
    }
    p=OV_VPTR_AT(self, 4);
    if (p) {
        if (p)OV004_VCALL_DTOR(p);
        OV_VPTR_AT(self, 4)=0;
    }
    return self;
}
