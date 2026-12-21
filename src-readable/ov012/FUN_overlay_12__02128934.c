// FUN_overlay_12__02128934 - readable. matched: src/ov012/FUN_overlay_12__02128934.c
/* Create a modal notice explaining why an item transfer failed. */
#define OV_SELF_02128934
#include "psz_ov012_b.h"

void CityFacB_StorageItemPanel_OpenErrorPrompt(int *self) {
    int quantity;
    void *child;
    const char *text;
    CityFacB_StorageItemPanel_ClosePrompt(self);
    quantity = 0;
    if (!EquipItem_IsEmpty(self + 8)) {
        Key key = *OV_PTR(Key *, (self + 8));
        quantity = OV_BOOL_TEST(ItemSlot_HasQuantity(&key));
    }
    if (!self[7] && self[6]) {
        child = HeapSys_AllocSmall(364);
        if (child)
            child = CityFac_NoticePrompt_Ctor(child, OV_VPTR(self[6]), CityFac_GfxBank_GetHandle(2), 7, 14);
        self[7] = OV_S32(child);
        if (child) {
            if (!self[1]) {
                if (quantity) {
                    text = (*OV_PTR(Lookup **, self[6]))[3](OV_VPTR(self[6]), 13);
                    text = CityFacB_StorageItemPanel_FormatItemNotice(self, text);
                    CityFac_Prompt_SetMessage(OV_VPTR(self[7]), text);
                } else {
                    text = (*OV_PTR(Lookup **, self[6]))[3](OV_VPTR(self[6]), 14);
                    CityFac_Prompt_SetMessage(OV_VPTR(self[7]), text);
                }
            } else {
                if (quantity) {
                    text = (*OV_PTR(Lookup **, self[6]))[3](OV_VPTR(self[6]), 15);
                    text = CityFacB_StorageItemPanel_FormatItemNotice(self, text);
                    CityFac_Prompt_SetMessage(OV_VPTR(self[7]), text);
                } else {
                    text = (*OV_PTR(Lookup **, self[6]))[3](OV_VPTR(self[6]), 16);
                    CityFac_Prompt_SetMessage(OV_VPTR(self[7]), text);
                }
            }
            CityFac_Prompt_AddOption(OV_VPTR(self[7]), 17);
        }
    }
}
