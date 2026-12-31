// FUN_overlay_18__02121ce0 - readable. matched: src/ov018/FUN_overlay_18__02121ce0.c
/* Return the horizontal pixel offset for the keyboard input box (-10 for wide-title modes). */
#define OV_SELF_02121CE0
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

int WirelessMenu_KbGetTextXOffset(int *kb_words)
{
    int kb_mode = *kb_words;
    int is_shifted = OV_BOOL_TEST(kb_mode == 1 || kb_mode == 3);
    if (is_shifted)
        return -10;
    return 0;
}

#ifdef __cplusplus
}
#endif
