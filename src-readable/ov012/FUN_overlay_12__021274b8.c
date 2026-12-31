// FUN_overlay_12__021274b8 - readable. matched: src/ov012/FUN_overlay_12__021274b8.c
/* Populate the Weapon Fortification list with fortifiable weapons and fees. */
#define OV_SELF_021274B8
#define OV012A_V_G_CITYFACA_FORTIFYFEETBL_1
#define OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_3
#define OV012A_V_G8ACTIONMGR_LOOKUPENTRY_1
#define OV012A_V_CITYFACA_ITEMLIST_SETENTRY_2
#include "psz_ov012_a.h"

void CityFacA_FortifyPopulateWeapons(char *self) {
    CityFacA_Resource_021274B8 *r; void *surface;
    char *player; char *inventory;
    int count; int i;
    CityFacA_Config_021274B8 current; CityFacA_Config_021274B8 base;
    CityFacA_Key_021274B8 key;

    CityFacA_ItemList_ResetBuckets();
    r = *(CityFacA_Resource_021274B8 **)(self + 12);
    surface = r->table->surface(r);
    if (surface) {
        char *text;
        r = *(CityFacA_Resource_021274B8 **)(self + 12);
        text = r->table->text(r, 20);
        TextLayer_DrawControlStr(surface, text, 18, 177, 2);
    }
    inventory = EquipBag_GetInstance() + 16;
    player = EquipBag_GetInstance();
    count = OV012A_DEREF_S16(inventory + 8);
    i = 0;
    base = g_CityFacA_FortifyWepCols;
    for (; i < count; i++) {
        unsigned char *item = G8ActionMgr_LookupEntry(inventory, i);
        if (!EquipItem_IsEmpty(item) && CityFacA_FortifyIsWeaponValid(self, item)) {
            unsigned short *record;
            key = *(CityFacA_Key_021274B8 *)item;
            record = CombatItemDB_GetWeaponGrindRec(&key);
            if (record) {
                int category = record[5] >> 11;
                if ((unsigned)category < 7) {
                    current = base;
                    current.words[0] = i;
                    current.words[1] = (i >= 0 && i < OV012A_DEREF_S16(player + 12)) ? ((*(void ***)(player + 8))[i] != 0) : 0;
                    current.words[5] = g_CityFacA_FortifyFeeTbl[category];
                    CityFacA_ItemList_SetEntry(item, &current);
                }
            }
        }
    }
}
