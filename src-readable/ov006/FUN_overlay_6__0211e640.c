// FUN_overlay_6__0211e640 - readable. matched: src/ov006/FUN_overlay_6__0211e640.c
/* Construct a 288-byte credits line, clearing fields and filling its glyph buffer with -1. */
#include "psz_ov006.h"

char *EndingCredits_LineCtor(char *line)
{
    OV_S32_AT(line, 0) = 0;
    FbMem_ZeroBytes(line + 4, OV006_GLYPH_BUF_BYTES);
    OV_S32_AT(line, 260) = 0;
    OV_S32_AT(line, 264) = 0;
    OV_S32_AT(line, 268) = 0;
    OV_S32_AT(line, 272) = 0;
    line[276] = 0;
    OV_S32_AT(line, 280) = 0;
    OV_S32_AT(line, 284) = 0;
    Mem_FillZeroBytes(line + 4, -1, OV006_GLYPH_BUF_BYTES);
    return line;
}
