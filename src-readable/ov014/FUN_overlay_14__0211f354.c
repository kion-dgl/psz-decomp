// FUN_overlay_14__0211f354 - readable. matched: src/ov014/FUN_overlay_14__0211f354.c
/* Return the horizontal text draw offset (-10 for wide modes 1 and 3, otherwise 0). */
#define OV_SELF_0211F354
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

int MainMenu_KbGetTextXOffset(MainMenuKb *kb)
{
    int mode = OV_S32(kb->input_mode);
    int shifted = OV_BOOL_TEST(mode == 1 || mode == 3);
    if (shifted)
        return -10;
    return 0;
}

#ifdef __cplusplus
}
#endif
