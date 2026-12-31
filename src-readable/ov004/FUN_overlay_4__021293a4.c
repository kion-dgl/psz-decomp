// FUN_overlay_4__021293a4 - readable. matched: src/ov004/FUN_overlay_4__021293a4.c
/* Clear the save prompt canvas and draw localized message 19 (save complete). */
#define OV_SELF_021293A4
#include "psz_ov004.h"

void FieldHud_SaveMenuDrawPromptDone(void **p)
{
    void *manager, *text;
    if (p[1]) {
        TextBoxCanvas_ClearSurface(p[1], 0);
        manager=Gp2_MsgMgrGetInstance();
        if (manager) {
            int handle=QuestTracker_GetActiveId(G8InteractPrompt_Get());
            text=ResourceTable_LookupEntry(manager, handle, 0, 19);
            TextLayer_DrawControlStr(p[1], text, 0, 0, 2);
        }
    }
}
