// FUN_overlay_12__021305d0 - readable. matched: src/ov012/FUN_overlay_12__021305d0.c
/* Unload the previewed weapon or mag model and tear down the 3D item preview camera. */
#define OV_SELF_021305D0
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_Exit3DPreview(int *self)
{
    void *cur_child;
    if (self[18] == 1) {
        MagMgr_ReleaseRender(MagMgr_GetInstance(), OV_VPTR(self[50]));
        self[50] = 0;
        cur_child = OV_VPTR(self[48]);
        if (cur_child) {
            if (cur_child) OV012C_VDESTROY(cur_child);
            self[48] = 0;
        }
        WeaponArchive_Reset();
        WeaponModelPool_Reset();
        ItemModelPool_Reset();
        MagMgr_Shutdown();
        ItemParamDB_ReleasePlayerEquip();
        PlayerManager_Destroy();
        if (g_ResMgr) Camera3D_Destroy(g_ResMgr);
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self + 46);
        CityFacC_Viewer3D_ExitDisplay();
    }
}
