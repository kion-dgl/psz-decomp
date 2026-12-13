// FUN_overlay_11__0211eee8 - readable. matched: src/ov011/FUN_overlay_11__0211eee8.c
/* Copy the narrow keyboard text into an output ASCII buffer, returning character count or -1. */
#define OV_SELF_0211EEE8
#include "psz_ov011.h"

int CharCreate_KbGetAsciiText(CharCreateKb *kb, signed char *out_buf, int capacity)
{
    int copy_idx;
    int pad_idx;
    int wide_mode = kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK);

    if (wide_mode)
        return -1;
    if (!CharCreate_KbHasNonSpaceChar(kb))
        return -1;
    if (out_buf && kb->ascii_buf) {
        for (copy_idx = 0; copy_idx < capacity && copy_idx < kb->max_len && kb->ascii_buf[copy_idx]; copy_idx++)
            out_buf[copy_idx] = kb->ascii_buf[copy_idx];
        for (pad_idx = copy_idx; pad_idx < capacity; pad_idx++)
            out_buf[pad_idx] = 0;
        return copy_idx;
    }
    return -1;
}
