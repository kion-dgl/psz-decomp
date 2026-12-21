// FUN_overlay_4__02129b2c - readable. matched: src/ov004/FUN_overlay_4__02129b2c.c
/* Look up the sprite glyph ID for a buff/debuff pair given HUD mode, type, and sign. */
#define OV_SELF_02129B2C
#include "psz_ov004.h"

unsigned int FieldHud_BadgeGetBuffGlyph(void *unused, int mode, int index, int subindex) {
    unsigned short table[2][2][2] = {
        { { 64, 65 }, { 66, 67 } },
        { { 88, 89 }, { 90, 91 } },
    };
    int row;
    if (mode == 0 || mode == 1 || mode == 5) row = 0;
    else row = 1;
    return table[row][index][subindex];
}
