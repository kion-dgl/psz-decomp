// FUN_overlay_17__02123e68 - readable. matched: src/ov017/FUN_overlay_17__02123e68.c
/* Duplicate and push a C string onto the StoryScriptVm string operand stack with overflow checking. */
#define OV_SELF_02123E68
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

void StoryScript_PushString(StoryScriptVm *vm, const char *src_str)
{
    int alloc_len;

    vm->CheckError(vm->str_stack_top >= 16, g_StoryScript_ErrStrStackOverflow);
    if (vm->str_stack_top < 16) {
        alloc_len = G10_StrLen(src_str) + 1;
        vm->str_stack[vm->str_stack_top] = OV_CPTR(psz_alloc_array_aligned(alloc_len, 16));
        Upper5_StrNCpy(vm->str_stack[vm->str_stack_top], src_str, alloc_len);
        vm->str_stack[vm->str_stack_top][alloc_len - 1] = 0;
        vm->str_stack_top++;
    }
}

#ifdef __cplusplus
}
#endif
