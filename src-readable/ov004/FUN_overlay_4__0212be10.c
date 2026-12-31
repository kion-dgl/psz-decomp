// FUN_overlay_4__0212be10 - readable. matched: src/ov004/FUN_overlay_4__0212be10.c
/* Forward an update tick to the quest info panel singleton if present. */
#define OV_SELF_0212BE10
#include "psz_ov004.h"

void FieldHud_QuestInfoUpdateGlobal(void)
{
    void *panel = g_FieldHud_QuestInfoGlobal.panel;

    if (panel)
        FieldHud_QuestInfoUpdate(panel);
}
