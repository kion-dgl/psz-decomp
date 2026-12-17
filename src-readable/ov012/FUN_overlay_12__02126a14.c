// FUN_overlay_12__02126a14 - readable. matched: src/ov012/FUN_overlay_12__02126a14.c
/* Populate the Element Synthesis list with available Element items from the bag. */
#define OV_SELF_02126A14
#define OV012A_V_G8ACTIONMGR_LOOKUPENTRY_1
#define OV012A_V_CITYFACA_ITEMLIST_SETENTRY_1
#define OV012A_V_CITYFACA_ITEMCAT_MAPSUBTYPEINDEX_1
#include "psz_ov012_a.h"

void CityFacA_ElemSynthPopulateElements(char *self) {
    CityFacA_Resource_02126A14 *r = *(CityFacA_Resource_02126A14 **)(self + 12);
    void *surface = r->table->surface(r);
    char *manager, *inventory; int count;
    CityFacA_Config_02126A14 current, base; int i;
    if (surface) {
        char *text;
        TextBoxCanvas_FillSurfaceRect(surface, 18, 177, 210, 10);
        r = *(CityFacA_Resource_02126A14 **)(self + 12);
        text = r->table->text(r, 19);
        TextLayer_DrawControlStr(surface, text, 18, 177, 2);
    }
    CityFacA_ItemList_ResetBuckets();
    CityFacA_ItemList_ClearBucketMeta();
    manager = g_CityFacA_CustomShopDispObj;
    if (manager)
        OV012A_DEREF_S32(manager + 144) = 1;
    inventory = EquipBag_GetInstance() + 16;
    count = OV012A_DEREF_S16(inventory + 8);
    i = 0;
    base = g_CityFacA_ElemSynthMatCols;
    for (; i < count; i++) {
        unsigned char *item = G8ActionMgr_LookupEntry(inventory, i);
        if (!EquipItem_IsEmpty(item) && item[0] == 3 && CityFacA_ItemCat_MapSubtypeIndex(item)) {
            current = base;
            current.words[0] = i;
            CityFacA_ItemList_SetEntry(item, &current);
        }
    }
}
