// FUN_overlay_6__0211ed24 - readable. matched: src/ov006/FUN_overlay_6__0211ed24.c
/* Read the next non-comment CRLF script line and split parenthesized comma-separated tokens. */
#include "psz_ov006.h"

signed char *EndingCredits_ScriptReadLine(EndingCreditsScript *parser)
{
    Mem_FillZeroBytes(parser->fields, 0, OV006_SCRIPT_FIELDS_BYTES);
    if (parser->buf) {
        int token_idx = 0;
        int char_idx = 0;
        int in_suffix = 0;
        int is_comment = OV_BOOL_TEST(parser->buf[parser->pos] == '#');

        while (parser->size > parser->pos) {
            int cursor = parser->pos;
            signed char cur_ch = parser->buf[cursor++];
            signed char next_ch = parser->buf[cursor];

            if (cur_ch == 0x0d && next_ch == 0x0a) {
                parser->pos += 2;
                if (is_comment == 1 || parser->fields[0][0] == 0)
                    return EndingCredits_ScriptReadLine(parser);
                return parser->fields[0];
            }
            if (is_comment != 1 && in_suffix != 1) {
                if (cur_ch == '(' || cur_ch == ',') {
                    token_idx++;
                    char_idx = 0;
                    if (token_idx >= 10)
                        token_idx = 9;
                } else if (cur_ch == ')')
                    in_suffix = 1;
                else {
                    OV006_SCRIPT_FIELD_CHAR(parser, token_idx, char_idx) = cur_ch;
                    char_idx++;
                }
            }
            parser->pos++;
        }
    }
    return 0;
}
