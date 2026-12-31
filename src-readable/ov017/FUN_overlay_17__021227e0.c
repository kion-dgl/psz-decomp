// FUN_overlay_17__021227e0 - readable. matched: src/ov017/FUN_overlay_17__021227e0.c
/* Append a PRINT output fragment to the VM's 256-byte output buffer when space permits. */
#define OV_SELF_021227E0
#define OV17_THUMB_CALLS_ARM
#include "psz_ov017.h"

void StoryScript_AppendOutput(StoryScriptOutView *vm, const char *fragment)
{
    int total_len = OV_S32(G10_StrLen(vm->output_buf)) + OV_S32(G10_StrLen(fragment)) + 1;

    if (total_len <= 256 && total_len > 0) {
        crt_strncat(vm->output_buf, fragment, G10_StrLen(fragment));
        vm->output_buf[total_len - 1] = 0;
    }
}
