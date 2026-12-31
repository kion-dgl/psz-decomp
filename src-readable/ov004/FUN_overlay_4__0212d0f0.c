// FUN_overlay_4__0212d0f0 - readable. matched: src/ov004/FUN_overlay_4__0212d0f0.c
/* Navigate rows and per-NPC tactic columns in the NPC tactics grid with SFX. */
#define OV_SELF_0212D0F0
#include "psz_ov004.h"

typedef struct {
    int pad0[18];
    int sel;
    int pad1;
    int vals[7];
    int anim[3];
    int dir;
} FieldHud_OptionMenuMoveCursor_Menu;

void FieldHud_OptionMenuMoveCursor(FieldHud_OptionMenuMoveCursor_Menu *self, int count) {
    int n;
    if (count < 0 || count > 3) return;
    if (Pad_IsHeld(128)) {
        self->sel++;
        if (self->sel > 3) self->sel = 0;
        if (self->sel >= count) self->sel = 3;
        StageAudio_PlayCue(0, 2, 0, 0, -1);
    } else if (Pad_IsHeld(64)) {
        self->sel--;
        if (self->sel >= count && self->sel != 3) self->sel = count - 1;
        if (self->sel < 0) self->sel = 3;
        StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
    if (self->sel < 0) self->sel = 0;
    if (self->sel >= count) return;
    if (Pad_IsHeld(16)) {
        n = self->sel;
        if (self->vals[n] >= 2) return;
        self->vals[n]++;
        self->anim[self->sel] = 3;
        self->dir = 1;
        StageAudio_PlayCue(0, 2, 0, 0, -1);
    } else if (Pad_IsHeld(32)) {
        n = self->sel;
        if (self->vals[n] <= 0) return;
        self->vals[n]--;
        self->anim[self->sel] = 3;
        self->dir = 2;
        StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
}
