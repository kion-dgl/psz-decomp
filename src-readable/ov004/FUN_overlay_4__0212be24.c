// FUN_overlay_4__0212be24 - readable. matched: src/ov004/FUN_overlay_4__0212be24.c
/* Destroy and free the quest info panel singleton and clear its global slot. */
#define OV_SELF_0212BE24
#include "psz_ov004.h"

void FieldHud_QuestInfoDestroy(void)
{
    void *p=g_FieldHud_QuestInfoGlobal.panel;
    if (p) {
        if (p) {
            FieldHud_QuestInfoDtor(p);
            psz_delete(p);
        }
    }
    g_FieldHud_QuestInfoGlobal.panel=0;
}
