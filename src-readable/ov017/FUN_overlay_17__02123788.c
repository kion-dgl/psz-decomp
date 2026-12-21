// FUN_overlay_17__02123788 - readable. matched: src/ov017/FUN_overlay_17__02123788.c
/* Execute BASIC script statements starting at script_pos until end-of-script, pause lock, or wait. */
#define OV_SELF_02123788
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_RunFromCursor(StoryScriptVm *vm, const char *script_pos)
{
    signed char sep_tok;

    StoryScript_SeekCursor(vm, script_pos);
    vm->token = 10;
    while ((sep_tok = vm->token)) {
        if (vm->pause_lock)
            return 0;
        vm->CheckError(sep_tok != 58 && sep_tok != 10, g_StoryScript_ErrMissingStmtSep);
        StoryScript_NextToken(vm);
        StoryScript_ExecStatement(vm);
        if (vm->wait_frames)
            return 0;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
