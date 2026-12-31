// FUN_overlay_17__02122770 - readable. matched: src/ov017/FUN_overlay_17__02122770.c
/* Format a script syntax/runtime error with its 1-based line number into the VM error buffer. */
#define OV_SELF_02122770
#include "psz_ov017.h"

void StoryScript_ReportError(StoryScriptErrorView *vm, int has_error, const char *err_msg)
{
    signed char *scan_ptr, *line_start;
    int line_num;

    if (!has_error)
        return;
    line_num = 1;
    line_start = vm->script_base;
    if (vm->cursor[-2] == 10)
        vm->cursor--;
    scan_ptr = vm->script_base;
    while (scan_ptr < vm->cursor - 1) {
        if (*scan_ptr == 10) {
            line_num++;
            line_start = scan_ptr + 1;
        }
        scan_ptr++;
    }
    vm->cursor[-1] = 0;
    crt_snprintf(vm->err_buf, 1024, g_StoryScript_ErrLineFmt, line_num, line_start, err_msg);
}
