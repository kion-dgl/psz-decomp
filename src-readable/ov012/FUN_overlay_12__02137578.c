// FUN_overlay_12__02137578 - readable. matched: src/ov012/FUN_overlay_12__02137578.c
/* Look up a string from the active quest/item message bank and draw it onto the stat canvas. */
#define OV_SELF_02137578
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawBankLabel(char *obj, int group, int index, int x, int y)
{
    void *cur_manager=Gp2_MsgMgrGetInstance();
    int handle=QuestTracker_GetActiveId(G8InteractPrompt_Get());
    if(cur_manager)TextLayer_DrawControlStr(obj+196,ResourceTable_LookupEntry(cur_manager,handle,group,index),x,y,2);
}
