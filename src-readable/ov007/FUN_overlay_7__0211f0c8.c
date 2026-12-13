// FUN_overlay_7__0211f0c8 - readable. matched: src/ov007/FUN_overlay_7__0211f0c8.c
/* Convert a 13-byte ASCII friend code into wide characters with a full-width space every 4 digits. */
#define OV_SELF_0211F0C8
#include "psz_ov007.h"

void ResultScreen_FormatFriendCodeWide(void *panel, unsigned short *wide_out, const signed char *ascii_in)
{
    int out_len = 0;
    int digit_idx;

    for (digit_idx = 0; digit_idx < 13; digit_idx++) {
        if (digit_idx % 4 == 0) {
            wide_out[out_len] = 0x3000;
            out_len++;
        }
        wide_out[out_len] = ascii_in[digit_idx];
        out_len++;
    }
}
