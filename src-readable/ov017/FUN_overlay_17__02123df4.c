// FUN_overlay_17__02123df4 - readable. matched: src/ov017/FUN_overlay_17__02123df4.c
/* Push a 32-bit integer onto the StoryScriptVm integer operand stack with overflow checking. */
#define OV_SELF_02123DF4
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

void StoryScript_PushInt(StoryScriptVm *vm, int int_val)
{
    int *vm_words = OV17_S32PTR(vm);

    vm->CheckError(vm_words[17] >= 16, g_StoryScript_ErrIntStackOverflow);
    if (vm_words[17] < 16) {
        (vm_words + vm_words[17])[1] = int_val;
        vm_words[17]++;
    }
}

#ifdef __cplusplus
}
#endif
