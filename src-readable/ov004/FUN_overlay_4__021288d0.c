// FUN_overlay_4__021288d0 - readable. matched: src/ov004/FUN_overlay_4__021288d0.c
/* Lazily populate the technique root menu's title and help text canvases. */
#define OV_SELF_021288D0
#include "psz_ov004.h"

void FieldHud_TechMenuDrawRootHelp(char *self)
{
    void *table;
    int index;
    if (!OV_S32_AT(self, 24)) {
        table=Gp2_MsgMgrGetInstance();
        if (table) {
            index=QuestTracker_GetActiveId(G8InteractPrompt_Get());
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 4), 0);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), ResourceTable_LookupEntry(table, index, 5, 0), 0, 22, 2);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 4), ResourceTable_LookupEntry(table, index, 5, 1), 0, 22, 2);
        }
        OV_S32_AT(self, 24)=1;
    }
}
