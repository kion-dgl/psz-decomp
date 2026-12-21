// FUN_overlay_14__0211f2ac - readable. matched: src/ov014/FUN_overlay_14__0211f2ac.c
/* Return non-zero if keycode is a valid glyph (0..49) or control key (50..56). */
#define OV_SELF_0211F2AC
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

int MainMenu_KbIsValidKeyCode(void *kb_unused, unsigned int key_code)
{
    if (key_code != MAINMENU_KB_KEY_NONE)
        return OV_BOOL_TEST(key_code <= 49u) || OV_BOOL_TEST(key_code >= 50u && key_code <= 56u);
    return 0;
}

#ifdef __cplusplus
}
#endif
