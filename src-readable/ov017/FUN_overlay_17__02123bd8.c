// FUN_overlay_17__02123bd8 - readable. matched: src/ov017/FUN_overlay_17__02123bd8.c
/* Destroy StoryScriptVm, freeing the loaded script buffer and destroying its symbol table and stack. */
#define OV_SELF_02123BD8
#include "psz_ov017.h"

void *StoryScript_Dtor(char *vm)
{
    OV17_S32_DEREF(vm) = OV_U32(g_StoryScript_Vtable) + 0u;
    OV17_S32_OFF(vm, 0xd0) = OV_U32(g_StoryScriptSymTable_Vtable) + 0u;
    if (OV17_VPTR_OFF(vm, 0x9d14)) {
        psz_delete_array(OV17_VPTR_OFF(vm, 0x9d14));
        OV17_VPTR_OFF(vm, 0x9d14) = 0;
    }
    StoryScriptSymTable_Dtor(OV17_RAW_OFF(vm, 0xd0));
    StoryScriptStack_Dtor(vm);
    return vm;
}
