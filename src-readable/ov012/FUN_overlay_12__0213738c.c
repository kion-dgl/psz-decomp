// FUN_overlay_12__0213738c - readable. matched: src/ov012/FUN_overlay_12__0213738c.c
/* Cycle the extended item stat panel page forward or backward on L/R shoulder input. */
#define OV_SELF_0213738C
#include "psz_ov012_c.h"

void CityFacC_ItemStat_PollPageSwitch(char *ctx)
{
    int cur_count=CityFacC_ItemStat_GetPageCount(ctx),old=*OV012C_S32PTR((ctx+356)),last=cur_count-1;
    if(Pad_IsHeld(256)&&!InputPad_TestHeldMask(512)) {
        ++*OV012C_S32PTR((ctx+356));
        if(*OV012C_S32PTR((ctx+356))>last)*OV012C_S32PTR((ctx+356))=0;
    }
    if(Pad_IsHeld(512)&&!InputPad_TestHeldMask(256)) {
        --*OV012C_S32PTR((ctx+356));
        if(*OV012C_S32PTR((ctx+356))<0)*OV012C_S32PTR((ctx+356))=last;
    }
    if(*OV012C_S32PTR((ctx+356))>=cur_count)*OV012C_S32PTR((ctx+356))=0;
    if(*OV012C_S32PTR((ctx+356))!=old) {
        TextBoxCanvas_ClearSurface(ctx+196,0);
        *OV012C_S32PTR((ctx+360))=1;
    }
}
