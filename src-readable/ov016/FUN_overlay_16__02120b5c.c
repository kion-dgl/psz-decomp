// FUN_overlay_16__02120b5c - readable. matched: src/ov016/FUN_overlay_16__02120b5c.c
/* Execute up to 32 credits script entries: render aligned text lines, return delay ms or -1 at end. */
#define OV_SELF_02120B5C
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

int MovieCreditsScript_Step(unsigned int *script, void *text_box)
{
    int line_idx, row_idx, align_type, char_idx, lead_ch, draw_x, fixed_sec;
    signed char *msg_text, *cmd_text;
    double parsed_val;
    unsigned long long delay_ticks;
    if (script[0] == 0) {
        for (line_idx = 0, row_idx = 0; line_idx < 32; line_idx++, row_idx++) {
            msg_text = ResourceTable_LookupEntry(Gp2_MsgMgrGetInstance(), script[3], 0, script[2]);
            cmd_text = ResourceTable_LookupEntry(Gp2_MsgMgrGetInstance(), script[3], 1, script[2]);
            ++script[2];
            align_type = 0;
            if (cmd_text) {
                lead_ch = cmd_text[0];
                if (!(lead_ch == '0' && cmd_text[1] < 32) && OV16_IS_DIGIT(lead_ch)) {
                    if (MSL_AsciiToDouble(cmd_text) > 0.0)
                        parsed_val = 0.5 + 4096.0 * MSL_AsciiToDouble(cmd_text);
                    else
                        parsed_val = 4096.0 * MSL_AsciiToDouble(cmd_text) - 0.5;
                    fixed_sec = OV_INT(parsed_val);
                    delay_ticks = OV_U64(OV_S64(fixed_sec) * 4096000) + 2048;
                    return OV_INT(delay_ticks >> 12) >> 12;
                }
                align_type = MovieCredits_ParseAlignTag(lead_ch);
            }
            if (msg_text) {
                if (!(msg_text[0] == '0' && msg_text[1] < 32)) {
                    for (char_idx = 0; char_idx < 64; char_idx++) {
                        if (msg_text[char_idx] < 32) {
                            msg_text[char_idx] = 0;
                            break;
                        }
                    }
                    if (align_type >= 0 && align_type < 6) {
                        draw_x = g_MovieCredits_AlignXTable[align_type];
                        if (align_type == 2 || align_type == 4)
                            draw_x -= 6 * (G10_StrLen(msg_text) >> 1);
                        MovieCredits_DrawLine(text_box, msg_text, draw_x, row_idx * 15 + 16);
                    }
                }
                if (align_type == 5) {
                    script[0] = 1;
                    break;
                }
            }
        }
    } else
        return -1;
    return 0;
}
