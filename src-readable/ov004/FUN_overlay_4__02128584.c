// FUN_overlay_4__02128584 - readable. matched: src/ov004/FUN_overlay_4__02128584.c
/* Move and wrap the technique menu cursor, playing SFX and invalidating text cache. */
#define OV_SELF_02128584
#include "psz_ov004.h"

void FieldHud_TechMenuMoveCursor(int *self, int *index, int count) {
    int changed = 0;
    if (Pad_IsHeld(128)) { changed = 1; (*index)++; if (*index >= count) *index = 0; }
    else if (Pad_IsHeld(64)) { changed = 1; (*index)--; if (*index < 0) *index = count - 1; }
    if (changed == 1) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        if (self[2] != 1) FieldHud_TechMenuClearCanvasesB(self);
    }
}
