// FUN_overlay_18__02121574 - readable. matched: src/ov018/FUN_overlay_18__02121574.c
/* Copy the entered non-blank ASCII string out of the keyboard buffer, zero-padding the tail. */
#define OV_SELF_02121574
#include "psz_ov018.h"

int WirelessMenu_KbGetAsciiText(unsigned int *kb_words, signed char *out_buf, int max_chars)
{
    int copy_idx, pad_idx;
    int is_wide = WIRELESSMENU_KB_IS_WIDE(kb_words[0]);
    if (is_wide)
        return -1;
    if (!WirelessMenu_KbHasNonSpaceChar(kb_words))
        return -1;
    if (out_buf && kb_words[35]) {
        for (copy_idx = 0; copy_idx < max_chars && copy_idx < OV_INT(kb_words[36])
             && OV_PTR(signed char *, kb_words[35])[copy_idx] != 0; copy_idx++)
            out_buf[copy_idx] = OV_PTR(signed char *, kb_words[35])[copy_idx];
        for (pad_idx = copy_idx; pad_idx < max_chars; pad_idx++)
            out_buf[pad_idx] = 0;
        return copy_idx;
    }
    return -1;
}
