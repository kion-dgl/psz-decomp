// FUN_overlay_4__0212bdec - readable. matched: src/ov004/FUN_overlay_4__0212bdec.c
/* Lazily allocate and construct the quest info panel singleton. */
#define OV_SELF_0212BDEC
#include "psz_ov004.h"

void FieldHud_QuestInfoCreate(void)
{
    if (!g_FieldHud_QuestInfoGlobal.panel) {
        void *p=psz_new(52);
        if (p)p=FieldHud_QuestInfoCtor(p);
        g_FieldHud_QuestInfoGlobal.panel=p;
    }
}
