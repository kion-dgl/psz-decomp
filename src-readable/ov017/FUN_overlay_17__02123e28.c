// FUN_overlay_17__02123e28 - readable. matched: src/ov017/FUN_overlay_17__02123e28.c
/* Push a 32-bit float word onto the StoryScriptVm float operand stack with overflow checking. */
#define OV_SELF_02123E28
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

void StoryScript_PushFloat(StoryScriptVm *vm, int float_bits)
{
    int *vm_words = OV17_S32PTR(vm);

    vm->CheckError(vm_words[34] >= 16, g_StoryScript_ErrFloatStackOverflow);
    if (vm_words[34] < 16) {
        (vm_words + vm_words[34])[18] = float_bits;
        vm_words[34]++;
    }
}

#ifdef __cplusplus
}
#endif
