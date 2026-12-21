// FUN_overlay_10__0211f408 - readable. matched: src/ov010/FUN_overlay_10__0211f408.c
/* Return nonzero if a keyboard key code represents a valid character or control button. */
#define OV_SELF_0211F408
#include "psz_ov010.h"

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_Kb_IsSelectableKey(void *kb, unsigned int keyCode)
{
    if (keyCode != 0xffff)
        return OV_BOOL_TEST(keyCode <= 49) || OV_BOOL_TEST(keyCode >= 50 && keyCode <= 56);
    return 0;
}
#ifdef __cplusplus
}
#endif
