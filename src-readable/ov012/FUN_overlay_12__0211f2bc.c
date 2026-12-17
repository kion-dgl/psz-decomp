// FUN_overlay_12__0211f2bc - readable. matched: src/ov012/FUN_overlay_12__0211f2bc.c
/* Teardown the guild counter quest list menu and detach its sprite handle. */
#define OV_SELF_0211F2BC
#include "psz_ov012_a.h"

void *CityFacA_QuestListMenuDtor(char *p) {
    CityFacA_QuestListCleanup(p);
    if (g_CityFacA_QuestListInstance == p) g_CityFacA_QuestListInstance = 0;
    SpriteMgr_AttachObject(p + 40);
    return p;
}
