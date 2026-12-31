// FUN_overlay_4__02128ec8 - readable. matched: src/ov004/FUN_overlay_4__02128ec8.c
/* Clear save prompt text, show the saving message, and start asynchronous save write. */
#define OV_SELF_02128EC8
#include "psz_ov004.h"

void FieldHud_SaveMenuStartSave(int *p)
{
    void *m, *text;
    SaveMgr_StartSlotRead(EquipBag_GetInstance());
    TextBoxCanvas_ClearSurface(OV_VPTR(p[2]), 0);
    TextBoxCanvas_ClearSurface(OV_VPTR(p[1]), 0);
    m=Gp2_MsgMgrGetInstance();
    if (m) {
        text=ResourceTable_LookupEntry(m, QuestTracker_GetActiveId(G8InteractPrompt_Get()), 0, 17);
        TextLayer_DrawControlStr(OV_VPTR(p[1]), text, 0, 0, 2);
        p[4]=3;
    }
}
