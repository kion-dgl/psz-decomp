// FUN_overlay_17__02124120 - readable. matched: src/ov017/FUN_overlay_17__02124120.c
/* Deleting destructor for StoryScriptSymTable: free the allocation and return its pointer. */
#define OV_SELF_02124120
#include "psz_ov017.h"

char *StoryScriptSymTable_DeletingDtor(char *sym_table)
{
    psz_delete(sym_table);
    return sym_table;
}
