// FUN_overlay_17__02122828 - readable. matched: src/ov017/FUN_overlay_17__02122828.c
/* Lex the next BASIC script token (identifier, constant, keyword, number, string, or punctuation). */
#define OV_SELF_02122828
#include "psz_ov017.h"

#define STORY_LEX_ADVANCE(v) do { (v)->cur_char = (v)->cursor[0]; (v)->cursor++; } while (0)

#ifdef __cplusplus
extern "C" {
#endif

int StoryScript_NextToken(StoryScriptVm *vm)
{
    int text_len = 0;
    unsigned int *sym_entry;

    vm->token_text[0] = 0;
    vm->token_start = vm->cursor;
    while (story_lex_is_ws(vm->cur_char))
        STORY_LEX_ADVANCE(vm);
    if (story_lex_is_comment(vm->cur_char)) {
        while (vm->cur_char != 10 && vm->cur_char)
            STORY_LEX_ADVANCE(vm);
    }
    if (story_lex_is_underscore(vm->cur_char)) {
        vm->token_value = 0;
        vm->token = -126;
        vm->token_text[text_len++] = vm->cur_char;
        STORY_LEX_ADVANCE(vm);
        while (StoryScript_IsAlpha(vm->cur_char) || story_lex_is_digit(vm->cur_char) || story_lex_is_underscore(vm->cur_char)) {
            vm->cur_char = StoryScript_ToUpper(vm->cur_char);
            if (text_len < 30)
                vm->token_text[text_len++] = vm->cur_char;
            STORY_LEX_ADVANCE(vm);
        }
        vm->token_text[text_len] = 0;
        sym_entry = StoryScriptSymTable_FindOrInsert(vm->sym_table, vm->token_text);
        vm->token_value = sym_entry[9];
    } else if (StoryScript_IsAlpha(vm->cur_char)) {
        while (StoryScript_IsAlpha(vm->cur_char) || story_lex_is_digit(vm->cur_char) || story_lex_is_underscore(vm->cur_char)) {
            vm->cur_char = StoryScript_ToUpper(vm->cur_char);
            if (text_len < 30)
                vm->token_text[text_len++] = vm->cur_char;
            STORY_LEX_ADVANCE(vm);
        }
        vm->token_text[text_len] = 0;
        sym_entry = StoryScriptSymTable_FindOrInsert(vm->sym_table, vm->token_text);
        if (!OV17_S8PTR(sym_entry)[32])
            OV17_S8PTR(sym_entry)[32] = -127;
        sym_entry = StoryScriptSymTable_FindOrInsert(vm->sym_table, vm->token_text);
        vm->token = OV17_S8PTR(sym_entry)[32];
        vm->token_value = ~0u;
        vm->CheckError(vm->token == -127 && vm->cur_char == '(', g_StoryScript_ErrFuncNotFoundLex);
    } else {
        int is_encoded_op = 0;

        if (vm->cur_char <= -96)
            is_encoded_op = 1;
        if (is_encoded_op) {
            vm->token = vm->cur_char;
            STORY_LEX_ADVANCE(vm);
            if (vm->token == -108) {
                vm->token_value = OV_S32(vm->cur_char);
                STORY_LEX_ADVANCE(vm);
            }
        } else if (story_lex_is_digit(vm->cur_char)) {
            vm->token_value = 0;
            vm->token = -126;
            while (story_lex_is_digit(vm->cur_char)) {
                vm->token_value = vm->token_value * 10 + story_lex_to_digit(vm->cur_char);
                STORY_LEX_ADVANCE(vm);
            }
        } else if (vm->cur_char == '"') {
            vm->token = -125;
            STORY_LEX_ADVANCE(vm);
            while (vm->cur_char != '"') {
                vm->CheckError(text_len >= 1024, g_StoryScript_ErrStrTooLong);
                vm->CheckError(vm->cur_char == 10 || vm->cur_char == 0, g_StoryScript_ErrMissingQuote);
                vm->token_text[text_len++] = vm->cur_char;
                STORY_LEX_ADVANCE(vm);
            }
            vm->token_text[text_len] = 0;
            STORY_LEX_ADVANCE(vm);
        } else {
            vm->token = vm->cur_char;
            if (vm->cur_char)
                STORY_LEX_ADVANCE(vm);
        }
    }
    return vm->token;
}

#ifdef __cplusplus
}
#endif
