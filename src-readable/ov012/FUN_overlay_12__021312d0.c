// FUN_overlay_12__021312d0 - readable. matched: src/ov012/FUN_overlay_12__021312d0.c
/* Construct the title-reward claim controller, populate unclaimed rewards, and fade in. */
#define OV_SELF_021312D0
#include "psz_ov012_c.h"

void *CityFacC_TitleReward_Ctor(char *ctx, void *parent)
{
    CityFacC_FacTask_Ctor(ctx,parent,0);
    *OV012C_U32PTR(ctx)=((unsigned int)g_CityFacC_TitleRewardVtable);
    *OV012C_S32PTR((ctx+64))=0;
    *OV012C_S32PTR((ctx+68))=0;
    FbMem_ZeroBytes(ctx+72,400);
    *OV012C_S32PTR((ctx+472))=-1;
    CityFacC_ScrollList_Reset(ctx+476);
    *OV012C_S32PTR((ctx+492))=0;
    *OV012C_S32PTR((ctx+496))=0;
    *OV012C_S32PTR((ctx+500))=0;
    *OV012C_S32PTR((ctx+504))=0;
    CityFacC_TitleReward_RebuildList(ctx);
    CityFacC_FacTask_StartFadeOut(ctx,1);
    return ctx;
}
