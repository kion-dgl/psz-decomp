// FUN_overlay_12__0212ef28 - readable. matched: src/ov012/FUN_overlay_12__0212ef28.c
/* Rotate, animate, and switch 3D enemy models during Bestiary 3D preview. */
#define OV_SELF_0212EF28
#include "psz_ov012_b.h"

void CityFacB_Bestiary_Update3DPreview(int *self)
{
    int previous,key;unsigned short angle;
    EnemyAiSched_TickV5(g_Arm9_EnemyAiSched);
    if(self[66]){
        if(self[56]>0){self[56]--;if(self[56]==0)G2_SetVisiblePlaneMask(1);}
        if(StageEvent_IsTrackEnding(OV_VPTR(self[66]),0))StageEvent_StartTrack(OV_VPTR(self[66]),0,self[65],4096,0);
        angle=*OV_U16PTR((self[66]+68));
        if(InputPad_TestHeldMask(512))angle+=768;
        else if(InputPad_TestHeldMask(256))angle-=768;
        *OV_U16PTR((self[66]+68))=angle;G8StageBoss_UpdateBody(OV_VPTR(self[66]));
    }
    if(self[18]>0){
        previous=self[59];CityFacB_Bestiary_PollListScroll(self);
        if(previous!=self[59]){
            CityFacB_Bestiary_UnloadActiveModel(self);self[67]=-1;self[55]=12;ColTable_ResetAll(ColliderMgr_GetInstance());return;
        }
        if(!self[66]&&self[67]==-1){
            self[55]=OV_UINT(self[55])-1u;
            if(self[55]<=0&&!ScreenFade_IsAnyActive()){
                key=(OV_S16PTR((OV_CPTR(self)+80)))[self[59]];
                if(key>=61&&key<=68){CityFac_Bestiary_RequestModelSwap(self);return;}
                if(key>-1){
                    if(self[64]){CityFac_Task_RequestClose(self,1);self[16]=3;return;}
                    CityFac_Bestiary_SpawnModel(self);
                }
            }
        }
    }
}
