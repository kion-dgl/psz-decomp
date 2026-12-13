// FUN_overlay_18__02121430 - readable. matched: src/ov018/FUN_overlay_18__02121430.c
/* Seed the soft keyboard's ASCII input buffer from a narrow string and redraw the text box. */
#define OV_SELF_02121430
#include "psz_ov018.h"

void WirelessMenu_KbSetAsciiText(WirelessMenuKbAsciiView *kb, signed char *src_str, int max_chars)
{
    int is_wide = WIRELESSMENU_KB_IS_WIDE(kb->mode);
    if (is_wide)
        return;
    if (!src_str || !kb->nbuf)
        return;
    if (max_chars >= kb->max_len)
        max_chars = kb->max_len;
    kb->cur_len = 0;
    while (kb->cur_len < max_chars) {
        signed char ch = src_str[kb->cur_len];
        if (ch == 0)
            break;
        kb->nbuf[kb->cur_len] = ch;
        kb->cur_len++;
    }
    TextBoxCanvas_ClearSurface(kb->text_box, 0);
    TextLayer_DrawControlStr(kb->text_box, kb->nbuf, 8, 0, 2);
}
