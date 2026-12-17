// FUN_overlay_17__02122e3c - readable. matched: src/ov017/FUN_overlay_17__02122e3c.c
/* Parse multiplicative expressions (*, /, MOD) with zero-divisor error checking. */
#define OV_SELF_02122E3C
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_ParseMulDiv(StoryScriptVm *vm)
{
    int acc = StoryScript_ParseUnary(vm);
    signed char op_tok;

    while ((op_tok = vm->token) == 42 || op_tok == 47 || op_tok == -114) {
        if (op_tok == 42) {
            StoryScript_NextToken(vm);
            acc = OV_S32(OV_U32(acc) * OV_U32(StoryScript_ParseUnary(vm)));
        } else {
            int rhs_div;

            StoryScript_NextToken(vm);
            rhs_div = StoryScript_ParseUnary(vm);
            vm->CheckError(rhs_div == 0, g_StoryScript_ErrSyntaxDivZero);
            if (op_tok == 47)
                acc = acc / OV_S32(vm->token_value);
            else
                acc = acc % OV_S32(vm->token_value);
        }
    }
    vm->token_value = acc;
    return vm->token_value;
}

#ifdef __cplusplus
}
#endif
