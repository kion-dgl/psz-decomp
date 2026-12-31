// FUN_overlay_4__02129368 - readable. matched: src/ov004/FUN_overlay_4__02129368.c
/* Clear the save prompt canvas and draw a localized message entry by ID. */
#define OV_SELF_02129368
#include "psz_ov004.h"

void FieldHud_SaveMenuDrawPromptMsg(void **p)
{
    void *manager, *text;
    TextBoxCanvas_ClearSurface(p[1], 0);
    manager=Gp2_MsgMgrGetInstance();
    if (manager) {
        int handle=QuestTracker_GetActiveId(G8InteractPrompt_Get());
        text=ResourceTable_LookupEntry(manager, handle, 0, 18);
        TextLayer_DrawControlStr(p[1], text, 0, 0, 2);
    }
}
