// FUN_overlay_4__021251dc - readable. matched: src/ov004/FUN_overlay_4__021251dc.c
/* Handle inventory group/row navigation, action confirm, and submenu/exit triggers. */
#define OV_SELF_021251DC
#include "psz_ov004.h"

void FieldHud_ItemMenuUpdateBrowse(char *self)
{
    int index;
    FieldHud_ItemMenuSwitchGroup(self);
    index=OV_S32_AT(self, 100);
    FieldHud_ItemMenuMoveCursor(self, OV_PTR(int *, self+56)+index, OV_PTR(int *, self+76)+index, ((short *)(self+132))[index]);
    if (Pad_IsRepeatPressed(2048)) {
        if (((short *)(self+132))[OV_S32_AT(self, 100)]>0) {
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            FieldHud_ItemMenuSetState(self, 4);
        } else StageAudio_PlayCue(0, 5, 0, 0, -1);
    }
    if ((OV_U32_AT(self, 188)&16)==0&&Pad_IsRepeatPressed(1)) {
        if (((short *)(self+132))[OV_S32_AT(self, 100)]) {
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            FieldHud_ItemMenuSetState(self, 6);
        } else StageAudio_PlayCue(0, 5, 0, 0, -1);
    }
    FieldHud_ItemMenuCheckCancelBack(self);
    FieldHud_ItemMenuCheckStartExit(self);
}
