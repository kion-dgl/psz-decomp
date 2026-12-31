// FUN_overlay_12__02131a04 - readable. matched: src/ov012/FUN_overlay_12__02131a04.c
/* Trigger a save dialog if rewards were claimed, or fade out to exit the title-reward UI. */
#define OV_SELF_02131A04
#include "psz_ov012_c.h"

int CityFacC_TitleReward_OnCancel(char *ctx)
{
    if(*OV012C_S32PTR((ctx+64))!=1)return 0;
    if(*OV012C_S32PTR((ctx+496))) {
        *OV012C_S32PTR((ctx+64))=2;
        *OV012C_S32PTR((ctx+500))=SaveMgr_StartSlotRead(EquipBag_GetInstance());
        CityFacC_TitleReward_ShowDialog(ctx,CityFacC_CatalogText_Lookup(0,26),0,-1,0,0);
    } else {
        *OV012C_S32PTR((ctx+64))=3;
        CityFacC_FacTask_StartFadeOut(ctx,1);
    }
    return 1;
}
