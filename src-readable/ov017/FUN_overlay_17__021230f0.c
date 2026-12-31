// FUN_overlay_17__021230f0 - readable. matched: src/ov017/FUN_overlay_17__021230f0.c
/* Execute one BASIC script statement (PRINT, IF, GOTO, GOSUB, FOR/NEXT, WHILE/WEND, assign, or call). */
#define OV_SELF_021230F0
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

void StoryScript_ExecStatement(StoryScriptVm *vm)
{
    char key_buf[32];
    unsigned int *sym_entry, *next_var;
    const StoryScriptBuiltin *cmd_desc;
    int expr_val, is_asc, loop_end, arg_idx, arg_type;
    unsigned int loop_start;
    const char *resume_pos;
    signed char *vm_bytes = OV17_S8PTR(vm);

    switch (vm_bytes[0x9d3c]) {
    case -107:
        do {
            StoryScript_NextToken(vm);
            if (vm_bytes[0x9d3c] == ':' || vm_bytes[0x9d3c] == 10 || vm_bytes[0x9d3c] == 0)
                break;
            if (vm_bytes[0x9d3c] == -125) {
                crt_snprintf(key_buf, 32, g_StoryScript_FmtStrPrint, OV17_CSTR_OFF(vm_bytes, 0x9d44));
                StoryScript_AppendOutput(vm, key_buf);
                StoryScript_NextToken(vm);
            } else {
                StoryScript_ParseExpression(vm);
                crt_snprintf(key_buf, 32, g_StoryScript_FmtIntPrint, OV17_U32_OFF(vm_bytes, 0x9d40));
                StoryScript_AppendOutput(vm, key_buf);
            }
        } while (vm_bytes[0x9d3c] == ';');
        break;
    case -124:
        StoryScript_NextToken(vm);
        expr_val = StoryScript_ParseExpression(vm);
        vm->CheckError(vm_bytes[0x9d3c] != -123, g_StoryScript_ErrMissingThen);
        if (!expr_val) {
            while (vm_bytes[0x9d3c] != 10 && vm_bytes[0x9d3c])
                StoryScript_NextToken(vm);
        } else
            vm_bytes[0x9d3c] = 10;
        break;
    case -121:
        StoryScript_NextToken(vm);
        vm->CheckError(vm_bytes[0x9d3c] != -127, g_StoryScript_ErrMissingLabelGoto);
        crt_strncat(OV17_CSTR_OFF(vm_bytes, 0x9d44), g_StoryScript_StrColonGoto, 2);
        sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), OV17_CSTR_OFF(vm_bytes, 0x9d44));
        StoryScript_SeekCursor(vm, OV17_CCHAR_PTR(sym_entry[9]));
        StoryScript_NextToken(vm);
        break;
    case -120:
        OV17_U32_OFF(vm_bytes, 0x9d30)++;
        crt_snprintf(key_buf, 32, g_StoryScript_FmtGosubKeyPush, OV17_U32_OFF(vm_bytes, 0x9d30));
        sym_entry = StoryScriptSymTable_FindOrInsert(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        StoryScript_NextToken(vm);
        sym_entry[9] = OV_U32(OV17_CCPTR_OFF(vm_bytes, 0x9d18) - 1);
        vm->CheckError(vm_bytes[0x9d3c] != -127, g_StoryScript_ErrMissingLabelGosub);
        crt_strncat(OV17_CSTR_OFF(vm_bytes, 0x9d44), g_StoryScript_StrColonGosub, 2);
        sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), OV17_CSTR_OFF(vm_bytes, 0x9d44));
        StoryScript_SeekCursor(vm, OV17_CCHAR_PTR(sym_entry[9]));
        StoryScript_NextToken(vm);
        break;
    case -119:
        vm->CheckError(OV_S32(OV17_U32_OFF(vm_bytes, 0x9d30)) <= 0, g_StoryScript_ErrReturnNoGosub);
        crt_snprintf(key_buf, 32, g_StoryScript_FmtGosubKeyPop, OV17_U32_OFF(vm_bytes, 0x9d30));
        OV17_U32_OFF(vm_bytes, 0x9d30)--;
        sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        StoryScript_SeekCursor(vm, OV17_CCHAR_PTR(sym_entry[9]));
        StoryScript_NextToken(vm);
        break;
    case -113:
        OV17_U32_OFF(vm_bytes, 0x9d34)++;
        crt_snprintf(key_buf, 32, g_StoryScript_FmtForKeyPush, OV17_U32_OFF(vm_bytes, 0x9d34));
        sym_entry = StoryScriptSymTable_FindOrInsert(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        sym_entry[9] = OV_U32(OV17_CCPTR_OFF(vm_bytes, 0x9d18) - 1);
        StoryScript_NextToken(vm);
        vm->CheckError(vm_bytes[0x9d3c] != -127, g_StoryScript_ErrMissingVarFor);
        sym_entry = StoryScript_ResolveVariable(vm);
        vm->CheckError(vm_bytes[0x9d3c] != '=', g_StoryScript_ErrMissingEqFor);
        StoryScript_NextToken(vm);
        StoryScript_ParseExpression(vm);
        sym_entry[9] = OV17_U32_OFF(vm_bytes, 0x9d40);
        vm->CheckError(vm_bytes[0x9d3c] != -112, g_StoryScript_ErrMissingToFor);
        StoryScript_NextToken(vm);
        StoryScript_ParseExpression(vm);
        if (vm_bytes[0x9d3c] == -110) {
            StoryScript_NextToken(vm);
            StoryScript_ParseExpression(vm);
        }
        break;
    case -111:
        resume_pos = OV17_CCPTR_OFF(vm_bytes, 0x9d18) - 1;
        is_asc = 1;
        StoryScript_NextToken(vm);
        next_var = 0;
        if (vm_bytes[0x9d3c] == -127)
            next_var = StoryScript_ResolveVariable(vm);
        vm->CheckError(OV_S32(OV17_U32_OFF(vm_bytes, 0x9d34)) <= 0, g_StoryScript_ErrNextNoFor);
        crt_snprintf(key_buf, 32, g_StoryScript_FmtForKeyPop, OV17_U32_OFF(vm_bytes, 0x9d34));
        sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        StoryScript_SeekCursor(vm, OV17_CCHAR_PTR(sym_entry[9]));
        StoryScript_NextToken(vm);
        sym_entry = StoryScript_ResolveVariable(vm);
        if (next_var && G10_StrCmp(OV17_CCHAR_PTR(next_var), OV17_CCHAR_PTR(sym_entry))) {
            StoryScript_SeekCursor(vm, resume_pos);
            StoryScript_NextToken(vm);
            vm->CheckError(1, g_StoryScript_ErrBadNextParam);
        }
        StoryScript_NextToken(vm);
        StoryScript_ParseExpression(vm);
        loop_start = OV17_U32_OFF(vm_bytes, 0x9d40);
        StoryScript_NextToken(vm);
        loop_end = StoryScript_ParseExpression(vm);
        if (OV_S32(loop_start) > OV_S32(OV17_U32_OFF(vm_bytes, 0x9d40)))
            is_asc = 0;
        if (vm_bytes[0x9d3c] == -110) {
            StoryScript_NextToken(vm);
            StoryScript_ParseExpression(vm);
            sym_entry[9] += OV17_U32_OFF(vm_bytes, 0x9d40);
        } else
            sym_entry[9]++;
        if ((is_asc && OV_S32(sym_entry[9]) > loop_end) || (!is_asc && OV_S32(sym_entry[9]) < loop_end)) {
            StoryScript_SeekCursor(vm, resume_pos);
            StoryScript_NextToken(vm);
            if (vm_bytes[0x9d3c] == -127)
                StoryScript_ResolveVariable(vm);
            OV17_U32_OFF(vm_bytes, 0x9d34)--;
        }
        break;
    case -106:
        OV17_U32_OFF(vm_bytes, 0x9d38)++;
        crt_snprintf(key_buf, 32, g_StoryScript_FmtWhileKeyPush, OV17_U32_OFF(vm_bytes, 0x9d38));
        sym_entry = StoryScriptSymTable_FindOrInsert(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        sym_entry[9] = OV17_U32_OFF(vm_bytes, 0x9d1c) - 1;
        StoryScript_NextToken(vm);
        if (!StoryScript_ParseExpression(vm)) {
            while (vm_bytes[0x9d3c] != -105)
                StoryScript_NextToken(vm);
            StoryScript_NextToken(vm);
        }
        break;
    case -105:
        vm->CheckError(OV_S32(OV17_U32_OFF(vm_bytes, 0x9d38)) <= 0, g_StoryScript_ErrWendNoWhile);
        crt_snprintf(key_buf, 32, g_StoryScript_FmtWhileKeyPop, OV17_U32_OFF(vm_bytes, 0x9d38));
        OV17_U32_OFF(vm_bytes, 0x9d38)--;
        sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), key_buf);
        StoryScript_SeekCursor(vm, OV17_CCHAR_PTR(sym_entry[9]));
        vm_bytes[0x9d3c] = ':';
        break;
    case -122:
        StoryScript_NextToken(vm);
        StoryScript_NextToken(vm);
        break;
    case -118:
        vm_bytes[0x9d3c] = 0;
        break;
    case -127:
        sym_entry = StoryScript_ResolveVariable(vm);
        vm->CheckError(vm_bytes[0x9d3c] != '=', g_StoryScript_ErrMissingEqAssign);
        StoryScript_NextToken(vm);
        StoryScript_ParseExpression(vm);
        sym_entry[9] = OV17_U32_OFF(vm_bytes, 0x9d40);
        break;
    case -108:
        expr_val = 0;
        if (OV17_U32_OFF(vm_bytes, 0x9d40) == ~0u) {
            sym_entry = StoryScriptSymTable_Find(OV17_RAW_OFF(vm_bytes, 0xd0), OV17_CSTR_OFF(vm_bytes, 0x9d44));
            vm->CheckError(!sym_entry, g_StoryScript_ErrFuncNotFoundCall);
            if (sym_entry)
                expr_val = sym_entry[9];
        } else
            expr_val = OV17_U32_OFF(vm_bytes, 0x9d40);
        cmd_desc = g_StoryScript_BuiltinTable + expr_val;
        expr_val = StoryScript_NextToken(vm);
        vm->CheckError(expr_val != '(', g_StoryScript_ErrMissingLParenCall);
        for (arg_idx = 0; arg_idx < 8; arg_idx++) {
            arg_type = cmd_desc->arg_types[arg_idx];
            if (!arg_type) {
                if (arg_idx == 0)
                    StoryScript_NextToken(vm);
                break;
            }
            StoryScript_NextToken(vm);
            StoryScript_ParseExpression(vm);
            switch (arg_type) {
            case 'i':
                StoryScript_PushInt(vm, OV17_U32_OFF(vm_bytes, 0x9d40));
                break;
            case 'f':
                StoryScript_PushFloat(vm, OV17_U32_OFF(vm_bytes, 0x9d40));
                break;
            case 's':
                StoryScript_PushString(vm, OV17_CSTR_OFF(vm_bytes, 0x9d44));
                break;
            }
        }
        vm->CheckError(vm_bytes[0x9d3c] != ')', g_StoryScript_ErrMissingRParenCall);
        cmd_desc->callback(vm);
        switch (cmd_desc->result_type) {
        case 'i':
            OV17_U32_OFF(vm_bytes, 0x9d40) = StoryScript_PopInt(vm);
            break;
        case 'f':
            OV17_U32_OFF(vm_bytes, 0x9d40) = StoryScript_PopFloat(vm);
            break;
        case 's':
            StoryScript_PopString(vm, OV17_CSTR_OFF(vm_bytes, 0x9d44), 1024);
            break;
        }
        StoryScript_NextToken(vm);
        break;
    case -104:
        vm_bytes[0xa144] = 0;
        StoryScript_NextToken(vm);
        break;
    case -103:
        break;
    }
}

#ifdef __cplusplus
}
#endif
