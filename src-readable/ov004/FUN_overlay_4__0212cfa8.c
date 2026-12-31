// FUN_overlay_4__0212cfa8 - readable. matched: src/ov004/FUN_overlay_4__0212cfa8.c
/* Update the NPC tactics selection grid and open confirmation on the apply row. */
#define OV_SELF_0212CFA8
#include "psz_ov004.h"

void FieldHud_OptionMenuUpdateList(int *self)
{
    FieldHud_OptionMenuMoveCursor(self, self[26]);
    FieldHud_OptionMenuDrawRowArrows(self);
    FieldHud_OptionMenuDrawGrid(self);
    if (Pad_IsRepeatPressed(1)&&self[18]==3) {
        self[17]=2;
        TextBoxCanvas_ClearSurface(self+1, 0);
        self[16]=0;
        FieldHud_OptionMenuDrawConfirmText(self);
        StageAudio_PlayCue(0, 0, 0, 0, -1);
    }
}
