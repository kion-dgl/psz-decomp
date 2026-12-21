// FUN_overlay_12__0212f4bc - readable. matched: src/ov012/FUN_overlay_12__0212f4bc.c
/* Advance the enemy encyclopedia state machine between init, browse, and boss preview. */
#define OV_SELF_0212F4BC
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_StepState(int *self)
{
    int cur_state = self[16];
    if (cur_state == 0) {
        CityFacC_TextCanvas_Clear();
        CityFacC_EnemyViewer_Init3DScene(self);
        CityFacC_FacTask_StartFadeIn(self, 0);
        *OV012C_S32PTR(g_CityFacC_FocusedTaskId)= self[2];
        self[16] = 4;
    } else if (cur_state == 2) {
        CityFacC_BgPanel_LoadSync(g_CityFacC_BossPreviewAvailTable[self[0x43]]);
        self[0x40] = 1;
        CityFacC_FacTask_StartFadeIn(self, 1);
        self[16] = 4;
    } else if (cur_state == 3) {
        self[0x40] = 0;
        CityFacC_BgPanel_LoadSync(OV_CVPTR(g_CityFacC_BgPanelEnemy3DRes));
        CityFacC_FacTask_StartFadeIn(self, 1);
        CityFacC_EnemyViewer_SpawnSelectedModel(self);
        self[16] = 4;
    } else if (cur_state == 5) {
        CityFacC_TextCanvas_ClearSubBg();
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), OV_CPTR(self)+ 244);
        CityFacC_EnemyViewer_Init3DScene(self);
        CityFacC_FacTask_StartFadeIn(self, 0);
        self[16] = 4;
    } else if (cur_state == 6) {
        CityFacC_EnemyViewer_Shutdown3DScene(self);
        CityFacC_EnemyViewer_LoadUiAssets(self);
        CityFacC_FacTask_StartFadeIn(self, 0);
        self[16] = 4;
    } else if (cur_state == 7) {
        int sub = self[17];
        if (sub == 1)
            CityFacC_EnemyViewer_Shutdown3DScene(self);
        else if (sub == 0) {
            CityFacC_TextCanvas_ClearSubBg();
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), OV_CPTR(self)+ 244);
        }
        self[17] = -1;
        *OV012C_S32PTR(g_CityFacC_FocusedTaskId)= -1;
        CityFacC_FacTask_InvokeDestroy(self);
    }
}
