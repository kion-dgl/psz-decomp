// FUN_overlay_4__02124f18 - readable. matched: src/ov004/FUN_overlay_4__02124f18.c
/* Cycle between the four inventory item groups on left/right input and reset info. */
#define OV_SELF_02124F18
#include "psz_ov004.h"

void FieldHud_ItemMenuSwitchGroup(int *self)
{
    int changed=0;
    if (Pad_IsHeld(16)) {
        self[25]++;
        if (self[25]>3)self[25]=0;
        self[38]=3;
        self[39]=0;
        changed=1;
    } else if (Pad_IsHeld(32)) {
        self[25]--;
        if (self[25]<0)self[25]=3;
        self[38]=3;
        self[39]=1;
        changed=1;
    }
    if (changed) {
        ItemInfoWin_ResetView(ItemInfoWin_GetInstance());
        self[47]&=~4;
        StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
}
