// FUN_overlay_6__0211e77c - readable. matched: src/ov006/FUN_overlay_6__0211e77c.c
/* Encode an ASCII credits string into font glyph indices, including *0..*4 special logo tokens. */
#define OV_SELF_0211E77C
#include "psz_ov006.h"

void EndingCredits_EncodeGlyphs(int *glyph_count_out, const signed char *text, int *glyphs_out)
{
    int idx;
    int ch;

    if (!text)
        return;
    glyph_count_out[0] = G10_StrLen(OV_PTR(const char *, text));
    for (idx = 0; idx < glyph_count_out[0]; idx++) {
        ch = text[idx];
        if (OV006_CTYPE_HAS(ch, OV006_CTYPE_UPPER))
            glyphs_out[idx] = ch - 'A';
        else if (OV006_CTYPE_HAS(ch, OV006_CTYPE_LOWER))
            glyphs_out[idx] = ch - OV006_GLYPH_LOWER_BIAS;
        else if (OV006_CTYPE_HAS(ch, OV006_CTYPE_DIGIT))
            glyphs_out[idx] = ch + OV006_GLYPH_DIGIT_BIAS;
        else {
            switch (ch) {
            case '*':
                switch (text[idx + 1]) {
                case '0':
                    glyphs_out[idx] = 0x49;
                    glyph_count_out[0] = 1;
                    return;
                case '1':
                    glyphs_out[idx] = 0x48;
                    glyph_count_out[0] = 1;
                    return;
                case '2':
                    glyphs_out[idx] = 0x4b;
                    glyph_count_out[0] = 1;
                    return;
                case '3':
                    glyphs_out[idx] = 0x4c;
                    glyph_count_out[0] = 1;
                    return;
                case '4':
                    glyphs_out[idx] = 0x4d;
                    glyph_count_out[0] = 1;
                    return;
                default:
                    glyphs_out[idx] = 0x34;
                    break;
                }
                break;
            case '.':
                glyphs_out[idx] = 0x35;
                break;
            case ' ':
                glyphs_out[idx] = 0x4e;
                break;
            case ',':
                glyphs_out[idx] = 0x36;
                break;
            case '-':
                glyphs_out[idx] = 0x37;
                break;
            case '/':
                glyphs_out[idx] = 0x38;
                break;
            case '#':
                glyphs_out[idx] = 0x39;
                break;
            case '&':
                glyphs_out[idx] = 0x3a;
                break;
            case '"':
                glyphs_out[idx] = 0x3b;
                break;
            case '(':
                glyphs_out[idx] = 0x3c;
                break;
            case ')':
                glyphs_out[idx] = 0x3d;
                break;
            case '\'':
                glyphs_out[idx] = 0x4a;
                break;
            default:
                return;
            }
        }
    }
}
