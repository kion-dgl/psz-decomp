// FUN_overlay_4__02129ca8 - readable. matched: src/ov004/FUN_overlay_4__02129ca8.c
/* Reload the minimap 2D resource for the active area block and reset marker rotation. */
#define OV_SELF_02129CA8
#include "psz_ov004.h"

void FieldHud_MinimapReloadArea(char *self)
{
    unsigned int x, y;
    unsigned short angle;
    if (*(int *)(OV_CPTR(QuestSceneFlow_GetInstance())+8)==0||*(int *)(OV_CPTR(QuestSceneFlow_GetInstance())+8)==10) {
        x=OV_U32_AT(self, 784)<<12;
        y=OV_U32_AT(self, 788)<<12;
        FieldHud_MinimapMarkerClear(self+4);
        OV_U32_AT(self, 12)=x;
        OV_U32_AT(self, 16)=y;
        OV_U16_AT(self, 6)=0U-AreaManager_GetBlockMarker(g_FieldHud_StageDescRef);
        OV_S32_AT(self, 20)=1;
        angle=OV_U16_AT(self, 6);
        if (angle==0x4000)OV_U32_AT(self, 12)-=4096;
        else if (angle==0x8000) {
            OV_U32_AT(self, 12)-=4096;
            OV_U32_AT(self, 16)-=4096;
        } else if (angle==0xc000)OV_U32_AT(self, 16)-=4096;
        if (OV_S32_AT(self, 800)!=-1)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self+800);
        OV_S32_AT(self, 800)=Res2d_QueueAsyncCellAndChar(G2dResMgr_GetInstance(), g_FieldHud_MinimapPathBuf, 2);
    }
    g_FieldHud_MinimapState[1]=0;
}
