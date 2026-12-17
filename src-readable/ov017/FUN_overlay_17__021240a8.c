// FUN_overlay_17__021240a8 - readable. matched: src/ov017/FUN_overlay_17__021240a8.c
/* Base destructor for the StoryScriptVm stack: restore base vtable and free all 16 string stack slots. */
#define OV_SELF_021240A8
#include "psz_ov017.h"

void *StoryScriptStack_Dtor(unsigned int *stack_obj)
{
    int slot_idx;

    stack_obj[0] = OV_U32(g_StoryScriptStack_Vtable);
    for (slot_idx = 0; slot_idx < 16; slot_idx++) {
        if (stack_obj[35 + slot_idx]) {
            psz_delete_array(OV_VPTR(stack_obj[35 + slot_idx]));
            stack_obj[35 + slot_idx] = 0;
        }
    }
    return stack_obj;
}
