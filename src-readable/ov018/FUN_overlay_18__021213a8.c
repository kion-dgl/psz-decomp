// FUN_overlay_18__021213a8 - readable. matched: src/ov018/FUN_overlay_18__021213a8.c
/* Seed the soft keyboard's UTF-16 input buffer from a wide string and redraw the text box. */
#define OV_SELF_021213A8
#include "psz_ov018.h"

void WirelessMenu_KbSetWideText(WirelessMenuKbWideView *kb, unsigned short *src_str, int max_chars)
{
    int is_wide = WIRELESSMENU_KB_IS_WIDE(kb->mode);
    if (!is_wide)
        return;
    if (!src_str || !kb->wbuf)
        return;
    if (max_chars >= kb->max_len)
        max_chars = kb->max_len;
    kb->cur_len = 0;
    while (kb->cur_len < max_chars) {
        unsigned short ch = src_str[kb->cur_len];
        if (ch == 0)
            break;
        kb->wbuf[kb->cur_len] = ch;
        kb->cur_len++;
    }
    TextBoxCanvas_ClearSurface(kb->text_box, 0);
    TextLayer_DrawWideStr(kb->text_box, kb->wbuf, 8, 0, 2);
}
