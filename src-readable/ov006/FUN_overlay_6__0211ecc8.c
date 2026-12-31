// FUN_overlay_6__0211ecc8 - readable. matched: src/ov006/FUN_overlay_6__0211ecc8.c
/* Open a named ending script file, bind its owning controller, and clear the token table. */
#include "psz_ov006.h"

int EndingCredits_ScriptOpen(unsigned int *script_words, void *controller, const char *path)
{
    if (EndingCredits_ScriptLoadFile(script_words, path) == 1) {
        script_words[168] = OV_UINT(controller);
        script_words[7] = 0;
        Mem_FillZeroBytes(script_words + 8, 0, OV006_SCRIPT_FIELDS_BYTES);
        return 1;
    }
    return 0;
}
