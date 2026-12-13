// FUN_overlay_6__0211e6e4 - readable. matched: src/ov006/FUN_overlay_6__0211e6e4.c
/* Reset a credits line, encode non-sentinel ASCII text into glyphs, and apply horizontal alignment. */
#include "psz_ov006.h"

void EndingCredits_LineSetText(char *line, const signed char *text, int align_mode)
{
    int half_offset;
    float rounded_offset;

    EndingCredits_LineReset(line);
    if (text) {
        if (text[0] == '0' && text[1] < 32)
            return;
        EndingCredits_EncodeGlyphs(line, text, line + 4);
        if (align_mode >= 0 && align_mode < 6) {
            OV_S32_AT(line, 260) = g_EndingCredits_AlignXTable[align_mode];
            if (align_mode == 2 || align_mode == 5) {
                half_offset = 6 * (OV_S32_AT(line, 0) / 2) - 3;
                if (half_offset > 0)
                    rounded_offset = 0.5f + OV_FLOAT(OV_INT(OV_UINT(half_offset) << 12));
                else
                    rounded_offset = OV_FLOAT(OV_INT(OV_UINT(half_offset) << 12)) - 0.5f;
                OV_S32_AT(line, 260) -= OV_INT(rounded_offset);
            }
            OV_U8_AT(line, 276) = align_mode;
            OV_S32_AT(line, 280) = 1;
        }
    }
}
