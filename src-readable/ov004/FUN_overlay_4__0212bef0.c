// FUN_overlay_4__0212bef0 - readable. matched: src/ov004/FUN_overlay_4__0212bef0.c
/* Refresh quest objective snapshot, render the quest frame, and rebuild text on change. */
#define OV_SELF_0212BEF0
#include "psz_ov004.h"

void FieldHud_QuestInfoUpdate(int *self)
{
    FieldHudDraw d;
    FieldHudQuestSnap snapshot;
    int i;
    if (G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(), self[7])&&self[8]==0)self[8]=1;
    d.h[0]=0;
    d.h[1]=0;
    d.h[2]=0;
    d.h[0]=6;
    d.xy[0]=0x5b000;
    d.xy[1]=0x10f000;
    SubHudSprite_Submit(&d, self[7]);
    QuestSlotList_Ctor(&snapshot);
    QuestTracker_CopyObjectives(G8InteractPrompt_Get(), &snapshot);
    if (self[12]!=snapshot.v[33])self[11]=0;
    self[12]=snapshot.v[33];
    FieldHud_QuestInfoDrawText(self);
    if (snapshot.v[33]<=3&&snapshot.v[33]>0&&self[7]!=-1) {
        for (i=0; i<snapshot.v[33]; i++) {
            if (self[3+i]==1)d.h[0]=6;
            else d.h[0]=7;
            d.xy[0]=0x5b000;
            d.xy[1]=(271+12*(i+1))<<12;
            SubHudSprite_Submit(&d, self[7]);
        }
    }
}
