// FUN_overlay_17__02122f14 - readable. matched: src/ov017/FUN_overlay_17__02122f14.c
/* Parse relational comparison expressions (=, >, >=, <>, <=, <) into a 0/1 boolean integer. */
#define OV_SELF_02122F14
#include "psz_ov017.h"

int StoryScript_ParseCompare(signed char *vm)
{
    int lhs_val = StoryScript_ParseAddSub(vm);

    if (vm[0x9d3c] == '=') {
        StoryScript_NextToken(vm);
        lhs_val = OV17_CMP_BOOL(lhs_val == StoryScript_ParseAddSub(vm));
    } else if (vm[0x9d3c] == '>') {
        StoryScript_NextToken(vm);
        if (vm[0x9d3c] == '=') {
            StoryScript_NextToken(vm);
            lhs_val = OV17_CMP_BOOL(lhs_val >= StoryScript_ParseAddSub(vm));
        } else
            lhs_val = OV17_CMP_BOOL(lhs_val > StoryScript_ParseAddSub(vm));
    } else if (vm[0x9d3c] == '<') {
        StoryScript_NextToken(vm);
        if (vm[0x9d3c] == '>') {
            StoryScript_NextToken(vm);
            lhs_val = OV17_CMP_BOOL(lhs_val != StoryScript_ParseAddSub(vm));
        } else if (vm[0x9d3c] == '=') {
            StoryScript_NextToken(vm);
            lhs_val = OV17_CMP_BOOL(lhs_val <= StoryScript_ParseAddSub(vm));
        } else
            lhs_val = OV17_CMP_BOOL(lhs_val < StoryScript_ParseAddSub(vm));
    }
    OV17_S32_OFF(vm, 0x9d40) = lhs_val;
    return OV17_S32_OFF(vm, 0x9d40);
}
