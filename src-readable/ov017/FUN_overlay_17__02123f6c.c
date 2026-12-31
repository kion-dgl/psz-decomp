// FUN_overlay_17__02123f6c - readable. matched: src/ov017/FUN_overlay_17__02123f6c.c
/* Pop a string from the StoryScriptVm string stack into dst_buf, free its heap copy, and return length. */
#define OV_SELF_02123F6C
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_PopString(StoryScriptVm *vm, char *dst_buf, int dst_cap)
{
    char *popped_str;
    int copy_len;

    vm->CheckError(vm->str_stack_top <= 0, g_StoryScript_ErrStrStackUnderflow);
    if (vm->str_stack_top <= 0)
        return 0;
    vm->str_stack_top--;
    popped_str = vm->str_stack[vm->str_stack_top];
    copy_len = G10_StrLen(popped_str) + 1;
    if (copy_len >= dst_cap)
        copy_len = dst_cap;
    Upper5_StrNCpy(dst_buf, popped_str, copy_len);
    psz_delete_array(vm->str_stack[vm->str_stack_top]);
    vm->str_stack[vm->str_stack_top] = 0;
    return copy_len;
}

#ifdef __cplusplus
}
#endif
