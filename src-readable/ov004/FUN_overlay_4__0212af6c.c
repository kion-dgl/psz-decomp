// FUN_overlay_4__0212af6c - readable. matched: src/ov004/FUN_overlay_4__0212af6c.c
/* Construct the target/pickup HUD banner, its text canvas, and cached target fields. */
#define OV_SELF_0212AF6C
#include "psz_ov004.h"

void *FieldHud_TargetHudCtor(char *self)
{
    void *p;
    OV_S32_AT(self, 0)=0;
    OV_S32_AT(self, 4)=0;
    OV_S32_AT(self, 8)=-1;
    OV_S32_AT(self, 12)=0;
    OV_S32_AT(self, 16)=0;
    OV_S16_AT(self, 20)=-1;
    OV_S16_AT(self, 22)=-1;
    OV_S32_AT(self, 24)=0;
    OV_S16_AT(self, 28)=0;
    OV_S16_AT(self, 46)=0;
    PSZ_Str16_Init(self+48);
    OV_S32_AT(self, 64)=0;
    OV_S32_AT(self, 68)=0;
    OV_S32_AT(self, 72)=0;
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 0)=p;
    FieldHud_TargetHudInitCanvas(self);
    OV_S16_AT(self, 28)=0;
    OV_S16_AT(self, 46)=0;
    TaskSlot_ClearRecord(self+48);
    return self;
}
