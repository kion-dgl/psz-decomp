// FUN_overlay_17__02123eec - readable. matched: src/ov017/FUN_overlay_17__02123eec.c
/* Pop a 32-bit integer from the StoryScriptVm integer operand stack with underflow checking. */
#define OV_SELF_02123EEC
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_PopInt(StoryScriptVm *vm)
{
    vm->CheckError(vm->int_stack_top <= 0, g_StoryScript_ErrIntStackUnderflow);
    if (vm->int_stack_top <= 0)
        return 0;
    vm->int_stack_top--;
    return vm->int_stack[vm->int_stack_top];
}

#ifdef __cplusplus
}
#endif
