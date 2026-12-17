// FUN_overlay_4__02129ad8 - readable. matched: src/ov004/FUN_overlay_4__02129ad8.c
/* Look up the sprite glyph ID for a status ailment given HUD mode and index. */
#define OV_SELF_02129AD8
#include "psz_ov004.h"

unsigned int FieldHud_BadgeGetAilmentGlyph(void *unused, int mode, int index) {
    unsigned short table[2][6] = {
        { 59, 60, 63, 58, 61, 62 },
        { 69, 84, 87, 68, 85, 86 },
    };
    int row;
    if (mode == 0 || mode == 1 || mode == 5) row = 0;
    else row = 1;
    return table[row][index];
}
