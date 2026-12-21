// FUN_overlay_17__02122d18 - readable. matched: src/ov017/FUN_overlay_17__02122d18.c
/* Parse a primary expression atom (variable, literal, parenthesized expression, or native call). */
#define OV_SELF_02122D18
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_ParsePrimary(StoryScriptVm *vm)
{
    int atom_val = 0;

    switch (vm->token) {
    case -127:
        StoryScript_ResolveVariable(vm);
        atom_val = vm->token_value;
        break;
    case -126:
        atom_val = vm->token_value;
        StoryScript_NextToken(vm);
        break;
    case 40:
        StoryScript_NextToken(vm);
        atom_val = StoryScript_ParseExpression(vm);
        vm->CheckError(vm->token != 41, g_StoryScript_ErrMissingRParenExpr);
        StoryScript_NextToken(vm);
        break;
    case -108:
        StoryScript_ExecStatement(vm);
        atom_val = vm->token_value;
        break;
    case 44:
        atom_val = vm->token_value;
        break;
    default:
        vm->CheckError(1, g_StoryScript_ErrSyntaxPrimary);
        break;
    }
    vm->token_value = atom_val;
    return vm->token_value;
}

#ifdef __cplusplus
}
#endif
