// FUN_overlay_14__0211ebec - readable. matched: src/ov014/FUN_overlay_14__0211ebec.c
/* Copy non-blank ASCII keyboard input to output and zero-pad remaining slots, or return -1. */
#define OV_SELF_0211EBEC
#include "psz_ov014.h"

int MainMenu_KbGetAsciiText(MainMenuKb *kb, signed char *out_buf, int capacity)
{
    int read_idx;
    int pad_idx;
    int wide_mode = kb->input_mode <= 3u && ((1u << kb->input_mode) & MAINMENU_KB_WIDE_MODE_MASK);

    if (wide_mode)
        return -1;
    if (!MainMenu_KbHasNonSpaceChar(kb))
        return -1;
    if (out_buf && kb->ascii_buf) {
        for (read_idx = 0; read_idx < capacity && read_idx < kb->max_len && kb->ascii_buf[read_idx] != 0; read_idx++)
            out_buf[read_idx] = kb->ascii_buf[read_idx];
        for (pad_idx = read_idx; pad_idx < capacity; pad_idx++)
            out_buf[pad_idx] = 0;
        return read_idx;
    }
    return -1;
}
