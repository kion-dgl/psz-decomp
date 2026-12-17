// FUN_overlay_14__0211eb68 - readable. matched: src/ov014/FUN_overlay_14__0211eb68.c
/* Copy non-blank wide keyboard input to output and zero-pad remaining slots, or return -1. */
#define OV_SELF_0211EB68
#include "psz_ov014.h"

int MainMenu_KbGetWideText(MainMenuKb *kb, unsigned short *out_buf, int capacity)
{
    int read_idx;
    int pad_idx;
    int wide_mode = 0;

    if (kb->input_mode <= 3u && (MAINMENU_KB_WIDE_MODE_MASK & (1u << kb->input_mode)))
        wide_mode = 1;
    if (!wide_mode)
        return -1;
    if (!MainMenu_KbHasNonSpaceChar(kb))
        return -1;
    if (out_buf && kb->wide_buf) {
        for (read_idx = 0; read_idx < capacity && read_idx < kb->max_len && kb->wide_buf[read_idx]; read_idx++)
            out_buf[read_idx] = kb->wide_buf[read_idx];
        for (pad_idx = read_idx; pad_idx < capacity; pad_idx++)
            out_buf[pad_idx] = 0;
        return read_idx;
    }
    return -1;
}
