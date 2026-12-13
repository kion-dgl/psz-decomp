// FUN_overlay_17__02123068 - readable. matched: src/ov017/FUN_overlay_17__02123068.c
/* Parse a full boolean expression combining AND/OR operators over logical-NOT terms. */
#define OV_SELF_02123068
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_ParseExpression(char *vm)
{
    int acc = StoryScript_ParseLogicalNot(vm);

    while (OV_S8_AT(vm, 0x9d3c) == -117 || OV_S8_AT(vm, 0x9d3c) == -116) {
        switch (OV_S8_AT(vm, 0x9d3c)) {
        case -117:
            StoryScript_NextToken(vm);
            if (OV_BOOL_TEST(StoryScript_ParseLogicalNot(vm) && acc))
                acc = 1;
            else
                acc = 0;
            break;
        case -116:
            StoryScript_NextToken(vm);
            if (OV_BOOL_TEST(StoryScript_ParseLogicalNot(vm) || acc))
                acc = 1;
            else
                acc = 0;
            break;
        }
    }
    OV_S32_AT(vm, 0x9d40) = acc;
    return OV_S32_AT(vm, 0x9d40);
}

#ifdef __cplusplus
}
#endif
