// FUN_overlay_14__0211f524 - readable. matched: src/ov014/FUN_overlay_14__0211f524.c
/* Return 1 if the keyboard text buffer contains at least one non-space character. */
#define OV_SELF_0211F524
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

int MainMenu_KbHasNonSpaceChar(MainMenuKb *kb)
{
    unsigned int mode = kb->input_mode;
    int space_ch = (mode == 0 || mode == 1 || mode == 3) ? 0x3000 : 0x20;
    if (OV014_ENUM_TEST(mode == 0 || mode == 1 || mode == 3)) {
        unsigned short glyph;
        for (int idx = 0; idx < kb->max_len && (glyph = kb->wide_buf[idx]) != 0; idx++) {
            if (space_ch != glyph)
                return 1;
        }
    } else {
        signed char ch;
        for (int idx = 0; idx < kb->max_len && (ch = kb->ascii_buf[idx]) != 0; idx++) {
            if (space_ch != ch)
                return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
