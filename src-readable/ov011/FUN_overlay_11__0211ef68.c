// FUN_overlay_11__0211ef68 - readable. matched: src/ov011/FUN_overlay_11__0211ef68.c
/* Export the current keyboard input into a tagged name structure and return character count. */
#define OV_SELF_0211EF68
#include "psz_ov011.h"

int CharCreate_KbExportTaggedName(CharCreateKb *kb, CharCreateTaggedName *out_name)
{
    int char_count;
    unsigned short wide_tmp[6];
    char ascii_tmp[12];
    CharCreateTaggedName wide_tagged, ascii_tagged;
    int wide_mode = 0;

    if (kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK))
        wide_mode = 1;
    if (wide_mode) {
        char_count = CharCreate_KbGetWideText(kb, wide_tmp, 6);
        if (char_count > 0) {
            TaggedName_InitUtf16(&wide_tagged, wide_tmp);
            TaggedName_Copy(out_name, &wide_tagged);
        }
    } else {
        char_count = CharCreate_KbGetAsciiText(kb, ascii_tmp, 12);
        if (char_count > 0) {
            TaggedName_InitAscii(&ascii_tagged, ascii_tmp);
            TaggedName_Copy(out_name, &ascii_tagged);
        }
    }
    return char_count;
}
