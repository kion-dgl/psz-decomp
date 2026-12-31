// FUN_overlay_17__02122c28 - readable. matched: src/ov017/FUN_overlay_17__02122c28.c
/* Resolve a scalar or indexed BASIC variable in the symbol table and load its value into token_value. */
#define OV_SELF_02122C28
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

void *StoryScript_ResolveVariable(StoryScriptVm *vm)
{
    char sym_key[32];
    void *sym_entry;

    Upper5_StrNCpy(sym_key, vm->token_text, 32);
    sym_key[31] = 0;
    StoryScript_NextToken(vm);
    if (vm->token == 40) {
        crt_strncat(sym_key, g_StoryScript_StrLParen, 2);
        do {
            StoryScript_NextToken(vm);
            vm->token_value = StoryScript_ParseExpression(vm);
            crt_snprintf(vm->token_text, 1024, g_StoryScript_FmtIntVar, vm->token_value);
            crt_strncat(sym_key, vm->token_text, G10_StrLen(vm->token_text));
            if (vm->token == 44)
                crt_strncat(sym_key, g_StoryScript_StrComma, 2);
        } while (vm->token == 44);
        vm->CheckError(vm->token != 41, g_StoryScript_ErrMissingRParenVar);
        crt_strncat(sym_key, g_StoryScript_StrRParen, 2);
        sym_entry = StoryScriptSymTable_FindOrInsert(vm->sym_table, sym_key);
        vm->token_value = OV17_S32PTR(sym_entry)[9];
        StoryScript_NextToken(vm);
    } else {
        sym_entry = StoryScriptSymTable_FindOrInsert(vm->sym_table, sym_key);
        vm->token_value = OV17_S32PTR(sym_entry)[9];
    }
    return sym_entry;
}

#ifdef __cplusplus
}
#endif
