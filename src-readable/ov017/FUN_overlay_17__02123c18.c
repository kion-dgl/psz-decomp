// FUN_overlay_17__02123c18 - readable. matched: src/ov017/FUN_overlay_17__02123c18.c
/* Deleting destructor for StoryScriptVm: free script buffer, run base dtors, and delete self. */
#define OV_SELF_02123C18
#include "psz_ov017.h"

char *StoryScript_DeletingDtor(char *vm)
{
    OV17_S32_DEREF(vm) = OV_U32(g_StoryScript_Vtable) + 0u;
    OV17_S32_OFF(vm, 208) = OV_U32(g_StoryScriptSymTable_Vtable) + 0u;
    if (OV17_VPTR_OFF(vm, 40212)) {
        psz_delete_array(OV17_VPTR_OFF(vm, 40212));
        OV17_S32_OFF(vm, 40212) = 0;
    }
    StoryScriptSymTable_Dtor(vm + 208);
    StoryScriptStack_Dtor(vm);
    psz_delete(vm);
    return vm;
}
