// FUN_overlay_18__02121c38 - readable. matched: src/ov018/FUN_overlay_18__02121c38.c
/* Return non-zero if a keyboard grid cell holds a selectable character or action key code. */
#define OV_SELF_02121C38
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

int WirelessMenu_KbIsValidKeyCode(void *unused_kb, unsigned int key_code)
{
    if (key_code != WIRELESSMENU_KB_KEY_NONE)
        return OV_BOOL_TEST(key_code <= 49) || OV_BOOL_TEST(key_code >= 50 && key_code <= 56);
    return 0;
}

#ifdef __cplusplus
}
#endif
