// FUN_overlay_17__0212301c - readable. matched: src/ov017/FUN_overlay_17__0212301c.c
/* Parse an optional logical NOT prefix operator over a comparison expression. */
#define OV_SELF_0212301C
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_ParseLogicalNot(char *vm)
{
    if (OV17_S8PTR(vm)[0x9d3c] == -115) {
        int is_zero;

        StoryScript_NextToken(vm);
        is_zero = OV_BOOL_TEST(StoryScript_ParseCompare(vm) == 0);
        OV17_S32_OFF(vm, 0x9d40) = OV_BOOL_TEST(is_zero);
    } else
        OV17_S32_OFF(vm, 0x9d40) = StoryScript_ParseCompare(vm);
    return OV17_S32_OFF(vm, 0x9d40);
}

#ifdef __cplusplus
}
#endif
