// FUN_overlay_11__0211f824 - readable. matched: src/ov011/FUN_overlay_11__0211f824.c
/* Return 1 if the keyboard text buffer contains at least one non-space character, else 0. */
#define OV_SELF_0211F824
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

int CharCreate_KbHasNonSpaceChar(CharCreateKb *kb)
{
    unsigned int mode = kb->input_mode;
    int space_glyph = (mode == 0 || mode == 1 || mode == 3) ? 0x3000 : 0x20;

    if (OV011_ENUM_TEST(mode == 0 || mode == 1 || mode == 3)) {
        unsigned short wide_ch;
        for (int idx = 0; idx < kb->max_len && (wide_ch = kb->wide_buf[idx]) != 0; idx++) {
            if (space_glyph != wide_ch)
                return 1;
        }
    } else {
        signed char narrow_ch;
        for (int idx = 0; idx < kb->max_len && (narrow_ch = kb->ascii_buf[idx]) != 0; idx++) {
            if (space_glyph != narrow_ch)
                return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
