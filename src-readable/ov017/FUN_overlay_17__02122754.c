// FUN_overlay_17__02122754 - readable. matched: src/ov017/FUN_overlay_17__02122754.c
/* Convert an ASCII lowercase letter to uppercase and return the result as a signed char. */
#define OV_SELF_02122754
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_ToUpper(int ch)
{
    int is_lower = OV_BOOL_TEST(ch >= 97 && ch <= 122);

    if (is_lower)
        ch -= 32;
    return OV_S8(ch);
}

#ifdef __cplusplus
}
#endif
