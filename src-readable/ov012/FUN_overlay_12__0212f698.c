// FUN_overlay_12__0212f698 - readable. matched: src/ov012/FUN_overlay_12__0212f698.c
/* Unload the previewed enemy model and tear down the 3D viewer subsystems. */
#define OV_SELF_0212F698
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_Shutdown3DScene(char *ctx)
{
    void *ptr;
    CityFacC_EnemyViewer_UnloadModel(ctx);
    *OV012C_S32PTR((ctx+268))=-1;
    *OV012C_S32PTR((ctx+256))=0;
    EffectBank_UnloadField();
    MagMgr_Shutdown();
    Col2DMgr_Destroy();
    ptr=g_ResMgr;
    if(ptr)Camera3D_Destroy(ptr);
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx+244);
    CityFacC_Viewer3D_ExitDisplay();
}
