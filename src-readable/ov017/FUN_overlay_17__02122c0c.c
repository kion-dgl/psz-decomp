// FUN_overlay_17__02122c0c - readable. matched: src/ov017/FUN_overlay_17__02122c0c.c
/* Reposition the StoryScript lexer cursor to target_pos and prime the current lookahead byte. */
#define OV_SELF_02122C0C
#include "psz_ov017.h"

void StoryScript_SeekCursor(char *vm, signed char *target_pos)
{
    OV17_S8PTR_AT(vm, 0x9d18) = target_pos;
    OV_S8_AT(vm, 0x9d3d) = *OV17_S8PTR_AT(vm, 0x9d18);
    ++OV17_S8PTR_AT(vm, 0x9d18);
}
