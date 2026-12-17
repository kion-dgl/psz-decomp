// FUN_overlay_4__0212b260 - readable. matched: src/ov004/FUN_overlay_4__0212b260.c
/* Draw the localized pickup prompt string when an active pickup target exists. */
#define OV_SELF_0212B260
#include "psz_ov004.h"

int FieldHud_TargetHudDrawPickupMsg(void **p)
{
    void *m, *text;
    if (G8Pickup_HasTarget()==1) {
        m=Gp2_MsgMgrGetInstance();
        if (m) {
            text=ResourceTable_LookupEntry(m, QuestTracker_GetActiveId(G8InteractPrompt_Get()), 0, 36);
            if (text)TextLayer_DrawControlStr(p[0], text, 0, 6, 2);
        }
        return 1;
    }
    return 0;
}
