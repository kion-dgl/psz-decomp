// FUN_overlay_6__0211ecb4 - readable. matched: src/ov006/FUN_overlay_6__0211ecb4.c
/* Free the loaded ending script buffer if allocated and return the script parser pointer. */
#define OV_SELF_0211ECB4
#include "psz_ov006.h"

void *EndingCredits_ScriptDtor(void *script)
{
    void *script_buf = OV_VPTR_AT(script, 0);

    if (script_buf)
        psz_delete_array(script_buf);
    return script;
}
