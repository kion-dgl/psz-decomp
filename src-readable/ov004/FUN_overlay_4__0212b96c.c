// FUN_overlay_4__0212b96c - readable. matched: src/ov004/FUN_overlay_4__0212b96c.c
/* Hit-test upper and lower sub-screen touch shortcut buttons and render their icons. */
#define OV_SELF_0212B96C
#include "psz_ov004.h"

typedef struct { unsigned short kind, a, b, padding; int x, y; } FieldHud_TouchBarUpdate_Draw;

void FieldHud_TouchBarUpdate(int *self) {
    FieldHud_TouchBarUpdate_Draw d;
    int upper[4], lower[4];
    if (self[0] == -1) return;
    d.kind = 0; d.a = 0; d.b = 0;
    HudRect4_Set(upper, 220, 100, 32, 40);
    HudRect4_Set(lower, 220, 145, 32, 40);
    if (!ScreenFade_IsAnyActive()) {
        if (Touch_HitTestTriggered(upper) && self[1] == 0) {
            if (FieldHud_TouchBarGetUpperMenuId(self) != -1) {
                StageAudio_PlayCue(0, 17, 0, 0, -1);
                self[2] = 1;
                self[3] = 0;
            }
        } else if (Touch_HitTestTriggered(lower) && self[2] == 0) {
            if (FieldHud_TouchBarGetLowerMenuId(self) != -1) {
                StageAudio_PlayCue(0, 17, 0, 0, -1);
                self[1] = 1;
                self[3] = 0;
            }
        }
    }
    if (FieldHud_TouchBarGetUpperMenuId(self) != -1) {
        d.kind = FieldHud_TouchBarGetUpperGlyph(self);
        d.x = 0xdf000; d.y = 0x13a000;
        SubHudSprite_Submit(&d, self[0]);
        d.kind = g_FieldHud_TouchBarGlyphs[self[2]];
        d.x = 0xdc000; d.y = 0x124000;
        SubHudSprite_Submit(&d, self[0]);
    }
    if (FieldHud_TouchBarGetLowerMenuId(self) != -1) {
        d.kind = FieldHud_TouchBarGetLowerGlyph(self);
        d.x = 0xdf000; d.y = 0x168000;
        SubHudSprite_Submit(&d, self[0]);
        d.kind = g_FieldHud_TouchBarGlyphs[self[1]];
        d.x = 0xdc000; d.y = 0x151000;
        SubHudSprite_Submit(&d, self[0]);
    }
    if (self[2]) {
        self[3]++;
        if (self[3] > 3) TouchMenu_QueueTransition(FieldHud_TouchBarMapCategory(self, FieldHud_TouchBarGetUpperMenuId(self)));
    } else if (self[1]) {
        self[3]++;
        if (self[3] > 3) TouchMenu_QueueTransition(FieldHud_TouchBarMapCategory(self, FieldHud_TouchBarGetLowerMenuId(self)));
    }
}
