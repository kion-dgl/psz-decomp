// FUN_overlay_11__02123360 - readable. matched: src/ov011/FUN_overlay_11__02123360.c
/* Forward confirm input from the name entry panel to the soft keyboard, playing error SFX on invalid key. */
#define OV_SELF_02123360
#include "psz_ov011.h"

int CharCreate_NamePanelOnConfirm(int *panel)
{
    if (!panel[1]) {
        panel[2] = 1;
        if (CharCreate_KbPressSelectedKey(CharCreate_KbGetInstance()))
            return 1;
        StageAudio_PlayCue(0, 5, 0, 0, -1);
        return 0;
    }
    return 0;
}
