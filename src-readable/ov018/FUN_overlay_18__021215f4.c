// FUN_overlay_18__021215f4 - readable. matched: src/ov018/FUN_overlay_18__021215f4.c
/* Export the soft keyboard's entered string into a tagged ASCII or UTF-16 name structure. */
#define OV_SELF_021215F4
#include "psz_ov018.h"

int WirelessMenu_KbExportTaggedName(unsigned int *kb_words, WirelessMenuTaggedName *out_name)
{
    int written_len;
    unsigned short wide_buf[6];
    char ascii_buf[12];
    WirelessMenuTaggedName wide_tag, ascii_tag;
    int is_wide = 0;
    if (WIRELESSMENU_KB_IS_WIDE(kb_words[0]))
        is_wide = 1;
    if (is_wide) {
        written_len = WirelessMenu_KbGetWideText(kb_words, wide_buf, 6);
        if (written_len > 0) {
            TaggedName_InitUtf16(&wide_tag, wide_buf);
            TaggedName_Copy(out_name, &wide_tag);
        }
    } else {
        written_len = WirelessMenu_KbGetAsciiText(kb_words, ascii_buf, 12);
        if (written_len > 0) {
            TaggedName_InitAscii(&ascii_tag, ascii_buf);
            TaggedName_Copy(out_name, &ascii_tag);
        }
    }
    return written_len;
}
