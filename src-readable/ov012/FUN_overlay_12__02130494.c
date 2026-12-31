// FUN_overlay_12__02130494 - readable. matched: src/ov012/FUN_overlay_12__02130494.c
/* Initialize the 3D preview camera, background, and lighting for an item model. */
#define OV_SELF_02130494
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_Enter3DPreview(int *self)
{
    const unsigned char *key = OV_U8PTR(self[39])+ 4 * self[44];
    unsigned cur_kind = key[1];
    struct Desc descriptor;
    struct Scene *scene;
    int *cur_object;
    const void *ptr;
    CityFacC_Viewer3D_EnterDisplay();
    ptr = g_CityFacC_Item3DAssetName;
    self[46] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), ptr, g_CityFacC_Item3DAssetGroup, 1);
    descriptor = g_CityFacC_ItemCamConfig;
    Camera3D_Create(&descriptor);
    scene = g_ResMgr;
    if (scene) {
        cur_object = scene->objs[scene->idx];
        if (cur_object) {
            cur_object[30] |= 2;
            cur_object[31] = g_CityFacC_ItemPreviewCamTable[cur_kind].fc;
        }
    }
    PlayerManager_Create(0);
    MagMgr_Startup();
    ItemModelPool_Init();
    WeaponModelPool_Init();
    WeaponArchive_Acquire();
    self[48] = (int)QuestActorFx_Spawn(SaveMgr_GetActiveRecord(EquipBag_GetInstance()), 0, 0);
    self[49] = 0;
    if (self[48]) {
        G10_ActorSetWorldPos(OV_VPTR(self[48]), g_CityFacC_ItemPreviewCamTable[cur_kind].fld_0, g_CityFacC_ItemPreviewCamTable[cur_kind].fld_4, 0);
        Participant_SetState(OV_VPTR(self[48]), g_CityFacC_ItemPreviewCamTable[cur_kind].fld_14);
    }
    ItemIdKey_Copy(self + 40, key);
    self[41] = 1;
    CityFacC_SpriteMgr_LoadSlot(0);
    CityFacC_SpriteMgr_LoadSlot(1);
    CityFacC_SpriteMgr_LoadSlot(4);
    CityFacC_BgPanel_SetMode(g_CityFacC_BgPanelCommonRes);
    CityFacC_BgPanel_LoadSync(g_CityFacC_BgPanelItem3DRes);
    self[47] = 1;
    self[18] = 1;
    self[54] = 0;
    self[55] = 0;
}
