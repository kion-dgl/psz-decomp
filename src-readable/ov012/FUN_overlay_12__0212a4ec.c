// FUN_overlay_12__0212a4ec - readable. matched: src/ov012/FUN_overlay_12__0212a4ec.c
/* Construct the trade session manager, snapshot inventory, and open the lobby. */
#define OV_SELF_0212A4EC
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_TradeMgr_Ctor(int *self, void *owner)
{
    char *inventory;
    void *player;
    int count, i;
    unsigned size;
    CityFac_Task_Ctor(self, owner, 0);
    self[0] = OV_S32(g_CityFacB_TradeMgrVtbl);
    self[16] = 0; self[17] = 0;
    { int x = OV012B_VOL_S32(g_Arm9_NullMemberPtr.x), y = OV012B_VOL_S32(g_Arm9_NullMemberPtr.y); self[18] = x; self[19] = y; }
    { int x = OV012B_VOL_S32(g_Arm9_NullMemberPtr.x), y = OV012B_VOL_S32(g_Arm9_NullMemberPtr.y); self[20] = x; self[21] = y; }
    self[22] = -1;
    TextTable_Ctor(self + 23, g_CityFacB_TradeMsgBankPath);
    self[27] = 0;
    CityFacB_TradeOfferTable_Ctor(self + 28);
    CityFacB_TradeOfferTable_Ctor(self + 68);
    CityFacB_TradeCursor_Reset(self + 108);
    self[111] = -1;
    self[112] = 0; self[113] = 0; self[114] = 0; self[115] = 0; self[116] = 0; self[117] = 0; self[118] = 0;
    self[119] = 0; self[120] = 0; self[121] = 0; self[122] = 0; self[123] = 0; self[124] = 0; self[125] = 0;
    CityFacB_TradeBackup_Ctor(self + 126);
    CityFac_UiInput_SetBlocked(0);
    CityFacB_TextMgr_Create(0);
    CityFac_GfxBank_Create(0);
    CityFacB_TradeOverlayFlag_Ensure();
    QuestBanner_CreateGlobal();
    inventory = OV_CPTR(EquipBag_GetInstance()) + 16;
    player = EquipBag_GetInstance();
    count = *OV_S16PTR((inventory + 8));
    if (count > 0) {
        size = OV_UINT(count) * 16;
        self[126] = OV_S32(psz_new_array(size));
        if (self[126]) {
            crt_memcpy(OV_VPTR(self[126]), ItemBag_GetSlot(inventory, 0), size);
            self[127] = EquipBag_FindWeaponSlot(player);
            self[128] = EquipBag_FindArmorSlot(player);
            self[129] = EquipBag_FindMagSlot(player);
            for (i = 0; i < 4; i++) self[130 + i] = EquipBag_FindEquippedUnit(player, OV_U8(i));
            self[135] = count;
            self[136] = *OV_S32PTR((OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance())) + 52));
            self[137] = 1;
        }
    } else self[137] = 1;
    self[18] = g_CityFacB_TradeStateHandlers[10].x;
    self[19] = g_CityFacB_TradeStateHandlers[10].y;
    (OV_PTR(Obj_a4ec *, self))->v14();
    CityFacB_TradeLobby_Create(OV_UINT(self));
    return self;
}

#ifdef __cplusplus
}
#endif
