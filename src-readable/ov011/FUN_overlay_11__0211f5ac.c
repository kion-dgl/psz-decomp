// FUN_overlay_11__0211f5ac - readable. matched: src/ov011/FUN_overlay_11__0211f5ac.c
/* Return nonzero if a keyboard key code represents a valid glyph (0..49) or action key (50..56). */
#define OV_SELF_0211F5AC
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

int CharCreate_KbIsValidKeyCode(void *kb_unused, unsigned int key_code)
{
    if (key_code != CHARCREATE_KB_KEY_NONE)
        return OV_BOOL_TEST(key_code <= 49u) || OV_BOOL_TEST(key_code >= 50u && key_code <= 56u);
    return 0;
}

#ifdef __cplusplus
}
#endif
