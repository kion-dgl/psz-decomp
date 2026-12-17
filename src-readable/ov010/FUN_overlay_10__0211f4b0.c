// FUN_overlay_10__0211f4b0 - readable. matched: src/ov010/FUN_overlay_10__0211f4b0.c
/* Return the horizontal text-box origin offset (-10 for wide nickname modes, 0 otherwise). */
#define OV_SELF_0211F4B0
#include "psz_ov010.h"

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_Kb_GetTextOffsetX(int *kb)
{
    int inputMode = *kb;
    int isWideLayout = OV_BOOL_TEST(inputMode == 1 || inputMode == 3);

    if (isWideLayout)
        return -10;
    return 0;
}
#ifdef __cplusplus
}
#endif
