// FUN_overlay_17__02123f20 - readable. matched: src/ov017/FUN_overlay_17__02123f20.c
/* Pop a 32-bit float word from the StoryScriptVm float operand stack with underflow checking. */
#define OV_SELF_02123F20
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_PopFloat(StoryScriptVm *vm)
{
    vm->CheckError(vm->float_stack_top <= 0, g_StoryScript_ErrFloatStackUnderflow);
    if (vm->float_stack_top <= 0)
        return 0;
    vm->float_stack_top--;
    return vm->float_stack[vm->float_stack_top];
}

#ifdef __cplusplus
}
#endif
