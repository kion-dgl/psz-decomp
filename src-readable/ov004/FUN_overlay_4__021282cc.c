// FUN_overlay_4__021282cc - readable. matched: src/ov004/FUN_overlay_4__021282cc.c
/* Update the technique top-level category menu (Attack/Support/Other) and handle input. */
#define OV_SELF_021282CC
#include "psz_ov004.h"

typedef struct {
    unsigned short h[3];
} FieldHud_TechMenuUpdateRoot_Icons3_021282cc;

void FieldHud_TechMenuUpdateRoot(int *self) {
    FieldHudTriple actions = g_FieldHud_TechRootActionMap;
    FieldHud_TechMenuUpdateRoot_Icons3_021282cc icons = *(const FieldHud_TechMenuUpdateRoot_Icons3_021282cc *)&g_FieldHud_TechMenuIconGlyphs[8];
    int i;
    for (i = 0; i < 3; i++)
        G9UiIcon_DrawAt(icons.h[i], 0x1a000, 0xf3000 + 53248 * i, self[9]);
    FieldHud_TechMenuMoveCursor(self, self + 4, 3);
    FieldHud_TechMenuDrawCursor(self);
    FieldHud_TechMenuDrawRootHelp(self);
    if (Pad_IsRepeatPressed(1)) {
        FieldHud_TechMenuSetState(self, actions.v[self[4]]);
        StageAudio_PlayCue(0, 0, 0, 0, -1);
    }
    if (Pad_IsRepeatPressed(2)) {
        FieldHud_TechMenuSetState(self, 5);
        G8GlobalEventMgr_Test(QuestSceneFlow_GetInstance(), 1, 1);
        StageAudio_PlayCue(0, 1, 0, 0, -1);
    }
}
