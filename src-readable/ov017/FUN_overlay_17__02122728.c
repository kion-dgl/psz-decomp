// FUN_overlay_17__02122728 - readable. matched: src/ov017/FUN_overlay_17__02122728.c
/* Return 1 if ch is an ASCII uppercase or lowercase letter, or 0 otherwise. */
#define OV_SELF_02122728
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_IsAlpha(int ch)
{
    if (OV_BOOL_TEST(ch >= 65 && ch <= 90) || OV_BOOL_TEST(ch >= 97 && ch <= 122))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
