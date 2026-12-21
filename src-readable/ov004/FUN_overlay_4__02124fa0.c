// FUN_overlay_4__02124fa0 - readable. matched: src/ov004/FUN_overlay_4__02124fa0.c
/* Move the inventory cursor by 1 or 5 rows (with L-page jump) and update info. */
#define OV_SELF_02124FA0
#include "psz_ov004.h"

void FieldHud_ItemMenuMoveCursor(int *self, int *index, int *top, int count)
{
    int changed=0, delta;
    if (Pad_IsHeld(128)) {
        if (InputPad_TestHeldMask(1024)) {
            *index+=5;
            if (*index>=count+4)*index=0;
            if (*index>count)*index=count-1;
        } else (*index)++;
        changed=1;
    } else if (Pad_IsHeld(64)) {
        if (InputPad_TestHeldMask(1024)) {
            *index-=5;
            if (*index==-5)*index=count-1;
            if (*index<0)*index=0;
        } else (*index)--;
        changed=1;
    }
    if (*index>=count)*index=0;
    if (*index<0)*index=count-1;
    self[23]=*top;
    delta=*index-*top;
    if (delta>=5)*top=*index-4;
    if (delta<0)*top=*index;
    if (*top<0)*top=4;
    if (count==0) {
        *index=0;
        *top=0;
    }
    if (self[23]!=*top)self[47]&=~4;
    if (changed) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        if (self[0]==10)ItemInfoWin_SetItemDesc(ItemInfoWin_GetInstance(), g_FieldHud_ItemDirectEntries+*index*20, 0, -1);
        else if (self[0]==3)ItemInfoWin_SetItemDesc(ItemInfoWin_GetInstance(), g_FieldHud_ItemGroupEntries+self[25]*1600+*index*20, 0, -1);
        self[47]&=~4;
    }
}
