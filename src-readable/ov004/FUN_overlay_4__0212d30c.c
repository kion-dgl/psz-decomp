// FUN_overlay_4__0212d30c - readable. matched: src/ov004/FUN_overlay_4__0212d30c.c
/* Lazily draw the NPC tactics confirmation prompt text and Yes/No labels. */
#define OV_SELF_0212D30C
#include "psz_ov004.h"

void FieldHud_OptionMenuDrawConfirmText(int *self)
{
    void *manager;
    int handle;
    const char *text;
    if (self[16])return;
    manager=Gp2_MsgMgrGetInstance();
    if (!manager)return;
    handle=QuestTracker_GetActiveId(G8InteractPrompt_Get());
    text=ResourceTable_LookupEntry(manager, handle, 7, 0);
    if (!text)return;
    TextLayer_DrawControlStr(self+1, text, 23, 0, 2);
    text=ResourceTable_LookupEntry(manager, handle, 0, 14);
    TextLayer_DrawControlStr(self+1, text, 91, 48, 2);
    text=ResourceTable_LookupEntry(manager, handle, 0, 15);
    TextLayer_DrawControlStr(self+1, text, 91, 60, 2);
    self[16]=1;
}
