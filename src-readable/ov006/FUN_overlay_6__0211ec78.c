// FUN_overlay_6__0211ec78 - readable. matched: src/ov006/FUN_overlay_6__0211ec78.c
/* Construct the ending script parser, setting its inactive flag and clearing the token table. */
#define OV_SELF_0211EC78
#include "psz_ov006.h"

int *EndingCredits_ScriptCtor(int *script_words)
{
    script_words[0] = 0;
    script_words[1] = 0;
    script_words[2] = 0;
    script_words[3] = 0;
    script_words[4] = 0;
    script_words[5] = 0;
    script_words[6] = 0;
    script_words[7] = 1;
    FbMem_ZeroBytes(script_words + 8, OV006_SCRIPT_FIELDS_BYTES);
    script_words[168] = 0;
    Mem_FillZeroBytes(script_words + 8, 0, OV006_SCRIPT_FIELDS_BYTES);
    return script_words;
}
