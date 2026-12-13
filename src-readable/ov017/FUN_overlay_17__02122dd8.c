// FUN_overlay_17__02122dd8 - readable. matched: src/ov017/FUN_overlay_17__02122dd8.c
/* Parse a unary prefix expression (optional unary +, unary -, or LET/prefix token). */
#define OV_SELF_02122DD8
#include "psz_ov017.h"

int StoryScript_ParseUnary(char *vm)
{
    switch (OV17_S8_OFF(vm, 0x9d3c)) {
    case -109:
        StoryScript_NextToken(vm);
        OV17_S32_OFF(vm, 0x9d40) = StoryScript_ParsePrimary(vm);
        break;
    case 43:
        StoryScript_NextToken(vm);
        OV17_S32_OFF(vm, 0x9d40) = StoryScript_ParsePrimary(vm);
        break;
    case 45:
        StoryScript_NextToken(vm);
        OV17_S32_OFF(vm, 0x9d40) = -StoryScript_ParsePrimary(vm);
        break;
    default:
        OV17_S32_OFF(vm, 0x9d40) = StoryScript_ParsePrimary(vm);
        break;
    }
    return OV17_S32_OFF(vm, 0x9d40);
}
