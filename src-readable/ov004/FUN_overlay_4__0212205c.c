// FUN_overlay_4__0212205c - readable. matched: src/ov004/FUN_overlay_4__0212205c.c
/* Update the Mag feed list, handling selection, feed confirm, detail, and cancel. */
#define OV_SELF_0212205C
#include "psz_ov004.h"

void FieldHud_MagMenuUpdateList(int *self)
{
    FieldHud_MagMenuDrawFrame(self);
    if (self[8]) {
        FieldHud_MagMenuDrawMagRows(self);
        FieldHud_MagMenuMoveCursor(self);
        FieldHud_MagMenuDrawRowCursor(self, self[21], self[22], 0);
        FieldHud_MagMenuCopyRow(self, g_FieldHud_MagMenuRows+self[21]*24);
        if (Pad_IsRepeatPressed(2048)) {
            FieldHud_MagMenuClearText(self);
            self[7]=self[6];
            self[6]=7;
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        }
        if (Pad_IsRepeatPressed(1)&&self[30]==0) {
            self[7]=self[6];
            self[6]=3;
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        }
    } else {
        if (Pad_IsRepeatPressed(1)&&self[30]==0) {
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        }
    }
    if (Pad_IsRepeatPressed(2)) {
        self[30]=1;
        StageAudio_PlayCue(0, 1, 0, 0, -1);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
    }
}
