// FUN_overlay_17__021223f4 - readable. matched: src/ov017/FUN_overlay_17__021223f4.c
/* Copy up to max_lines of dialogue text into dst_buf, expanding inline <tag> markers and control codes. */
#define OV_SELF_021223F4
#include "psz_ov017.h"

int StoryDialog_FormatPageText(
    void *dialog_ctrl,
    char *dst_buf,
    unsigned int dst_cap,
    const char **src_cursor,
    int max_lines)
{
    unsigned int out_pos;
    int line_count = 0;
    char expanded_buf[256];

    for (out_pos = 0; out_pos < dst_cap; out_pos++) {
        signed char cur_ch = **src_cursor;

        if (cur_ch == 0) {
            dst_buf[out_pos] = 0;
            break;
        }
        if (cur_ch == '\n') {
            line_count++;
            if (line_count == max_lines) {
                dst_buf[out_pos] = 0;
                (*src_cursor)++;
                break;
            }
        }
        if (cur_ch == '<') {
            int page_break = 0;
            unsigned int ins_len = 0;

            switch (StoryDialog_ExpandTag(dialog_ctrl, expanded_buf, 256, *src_cursor)) {
            case 0: {
                unsigned int copy_idx;

                ins_len = PSZ_StrNLen(expanded_buf, 255);
                for (copy_idx = 0; copy_idx < ins_len; copy_idx++)
                    dst_buf[out_pos + copy_idx] = expanded_buf[copy_idx];
                break;
            }
            case 1:
                dst_buf[out_pos] = 0;
                page_break = 1;
                break;
            }
            while (**src_cursor != '>')
                (*src_cursor)++;
            (*src_cursor)++;
            out_pos += ins_len;
            if (page_break == 1) {
                if (**src_cursor == '\n')
                    (*src_cursor)++;
                break;
            }
        }
        cur_ch = **src_cursor;
        if (cur_ch == 1) {
            int skip_idx;

            dst_buf[out_pos] = 0;
            for (skip_idx = 0; skip_idx < 8; skip_idx++)
                (*src_cursor)++;
        } else {
            dst_buf[out_pos] = cur_ch;
            (*src_cursor)++;
        }
    }
    return 1;
}
