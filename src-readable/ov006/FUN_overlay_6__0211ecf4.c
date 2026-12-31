// FUN_overlay_6__0211ecf4 - readable. matched: src/ov006/FUN_overlay_6__0211ecf4.c
/* Synchronously load a named script file into an aligned buffer and reset the read cursor. */
#define OV_SELF_0211ECF4
#include "psz_ov006.h"

int EndingCredits_ScriptLoadFile(unsigned int *script_words, const char *path)
{
    if (path) {
        int file_size = 0;

        script_words[0] = OV_UINT(File_LoadSync(path, &file_size, 16));
        if (script_words[0]) {
            script_words[1] = file_size;
            script_words[2] = 0;
            return 1;
        }
    }
    return 0;
}
