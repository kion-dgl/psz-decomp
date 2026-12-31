// FUN_overlay_11__0211ee64 - readable. matched: src/ov011/FUN_overlay_11__0211ee64.c
/* Copy the wide keyboard text into an output UTF-16 buffer, returning character count or -1. */
#define OV_SELF_0211EE64
#include "psz_ov011.h"

int CharCreate_KbGetWideText(CharCreateKb *kb, unsigned short *out_buf, int capacity)
{
    int copy_idx;
    int pad_idx;
    int wide_mode = 0;

    if (kb->input_mode <= 3u && (CHARCREATE_KB_WIDE_MODE_MASK & (1u << kb->input_mode)))
        wide_mode = 1;
    if (!wide_mode)
        return -1;
    if (!CharCreate_KbHasNonSpaceChar(kb))
        return -1;
    if (out_buf && kb->wide_buf) {
        for (copy_idx = 0; copy_idx < capacity && copy_idx < kb->max_len && kb->wide_buf[copy_idx]; copy_idx++)
            out_buf[copy_idx] = kb->wide_buf[copy_idx];
        for (pad_idx = copy_idx; pad_idx < capacity; pad_idx++)
            out_buf[pad_idx] = 0;
        return copy_idx;
    }
    return -1;
}
