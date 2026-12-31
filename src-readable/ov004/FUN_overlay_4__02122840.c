// FUN_overlay_4__02122840 - readable. matched: src/ov004/FUN_overlay_4__02122840.c
/* Move and wrap the Mag list cursor, update the 5-row viewport, and sync info panel. */
#define OV_SELF_02122840
#include "psz_ov004.h"

void FieldHud_MagMenuMoveCursor(int *self)
{
    int changed=0, old, delta;
    if (self[8]>0) {
        if (Pad_IsHeld(128)) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            self[21]++;
            if (self[21]>=self[8])self[21]=0;
            changed=1;
        } else if (Pad_IsHeld(64)) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            self[21]--;
            if (self[21]<0)self[21]=self[8]-1;
            changed=1;
        }
    }
    if (changed) {
        FieldHud_MagMenuCopyRow(self, g_FieldHud_MagMenuRows+self[21]*24);
        ItemInfoWin_SetItemDesc(ItemInfoWin_GetInstance(), self, 0, -1);
    }
    old=self[22];
    delta=self[21]-old;
    if (delta>=5)self[22]=self[21]-4;
    if (delta<0)self[22]=self[21];
    if (self[22]<0)self[22]=4;
    if (old!=self[22])self[28]=0;
}
