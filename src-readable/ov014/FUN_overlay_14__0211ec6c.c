// FUN_overlay_14__0211ec6c - readable. matched: src/ov014/FUN_overlay_14__0211ec6c.c
/* Export entered keyboard text into a tagged-name record according to wide or ASCII mode. */
#define OV_SELF_0211EC6C
#include "psz_ov014.h"

int MainMenu_KbExportTaggedName(MainMenuKb *kb, MainMenuTaggedName *out_name)
{
    int copied_len;
    unsigned short wide_chars[6];
    char ascii_chars[12];
    int wide_mode = 0;
    MainMenuTaggedName wide_tagged;
    MainMenuTaggedName ascii_tagged;

    if (kb->input_mode <= 3u && ((1u << kb->input_mode) & MAINMENU_KB_WIDE_MODE_MASK))
        wide_mode = 1;
    if (wide_mode) {
        copied_len = MainMenu_KbGetWideText(kb, wide_chars, 6);
        if (copied_len > 0) {
            TaggedName_InitUtf16(&wide_tagged, wide_chars);
            TaggedName_Copy(out_name, &wide_tagged);
        }
    } else {
        copied_len = MainMenu_KbGetAsciiText(kb, ascii_chars, 12);
        if (copied_len > 0) {
            TaggedName_InitAscii(&ascii_tagged, ascii_chars);
            TaggedName_Copy(out_name, &ascii_tagged);
        }
    }
    return copied_len;
}
