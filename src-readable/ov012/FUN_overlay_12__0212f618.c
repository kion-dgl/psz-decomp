// FUN_overlay_12__0212f618 - readable. matched: src/ov012/FUN_overlay_12__0212f618.c
/* Initialize the 3D camera, collision, mag, effect bank, and background for enemy preview. */
#define OV_SELF_0212F618
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_Init3DScene(char *ctx)
{
    Config cfg_val;
    CityFacC_Viewer3D_EnterDisplay();
    cfg_val=*(const Config *)g_CityFacC_EnemyCamConfig;
    Camera3D_Create(&cfg_val);
    Col2DMgr_Create();
    MagMgr_Startup();
    EffectBank_LoadField();
    CityFacC_SpriteMgr_LoadSlot(0);
    CityFacC_SpriteMgr_LoadSlot(1);
    CityFacC_SpriteMgr_LoadSlot(4);
    *OV012C_S32PTR((ctx+244))=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(g_CityFacC_Enemy3DAssetName),OV_VPTR(g_CityFacC_Enemy3DAssetGroup),1);
    CityFacC_BgPanel_SetMode(OV_VPTR(g_CityFacC_BgPanelCommonRes));
    CityFacC_BgPanel_LoadSync(OV_VPTR(g_CityFacC_BgPanelEnemy3DRes));
    *OV012C_S32PTR((ctx+248))=1;
    *OV012C_S32PTR((ctx+68))=1;
}
