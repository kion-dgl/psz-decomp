// FUN_overlay_17__02122ec4 - readable. matched: src/ov017/FUN_overlay_17__02122ec4.c
/* Parse additive expressions (+ and -) and store the accumulated result in token_value. */
#define OV_SELF_02122EC4
#include "psz_ov017.h"

unsigned int StoryScript_ParseAddSub(StoryScriptAddSubView *vm)
{
    unsigned int acc = StoryScript_ParseMulDiv(vm);

    while (vm->token == '+' || vm->token == '-') {
        switch (vm->token) {
        case '+':
            StoryScript_NextToken(vm);
            acc += StoryScript_ParseMulDiv(vm);
            break;
        case '-':
            StoryScript_NextToken(vm);
            acc -= StoryScript_ParseMulDiv(vm);
            break;
        }
    }
    vm->token_value = acc;
    return vm->token_value;
}
