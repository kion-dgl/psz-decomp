// FUN_overlay_12__02132838 - readable. matched: src/ov012/FUN_overlay_12__02132838.c
/* Render the shop list rows, icons, item names, prices/quantities, tabs, and detail panel. */
#define OV_SELF_02132838
#include "psz_ov012_c.h"

void CityFacC_ShopList_Render(struct Self *self)
{
    char cur_name[28];
    Point icon, pos1, pos2;
    Key key, currency_key;
    int cur_flag, cur_flag2;
    struct Page *page;
    int cur_count, cur_mode, cur_row;
    struct Entry *entry;
    int cur_money, cur_currency, cur_handle, pos_x, cur_style, cur_yOff, idx;
    cur_flag = OV_BOOL_TEST(self->ready);
    if (cur_flag == 0)
        return;
    cur_flag2 = 1;
    if ((self->flags & 1) == 0)
        cur_flag2 = 0;
    if (cur_flag2) {
        CityFacC_ShopInfoWin_ClearSurfaces(1);
        return;
    }
    page = &self->pages[self->pageIdx];
    if (self->dirtyPage) {
        CityFacC_ShopList_LoadTabScroll(page, &self->fld_64);
        self->dirtyPage = 0;
    }
    cur_count = page->count;
    if (self->dirtyNames) {
        int pos_y;
        self->dirtyNames = 0;
        CityFacC_ShopList_ClearTextRect(self);
        pos_y = self->fld_98;
        for (idx = 0; idx < 5; idx++, pos_y += 16) {
            int index = idx + self->top;
            if (index < cur_count) {
                if (ItemName_FormatFull(cur_name, &page->entries[index], 1))
                    CityFacC_TextCanvas_DrawControlStr(cur_name, self->fld_94, pos_y, 2);
            }
        }
    }
    cur_handle = CityFacC_SpriteMgr_GetHandle(1);
    cur_mode = self->mode;
    cur_money = *OV012C_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 52));
    CityFacC_ShopItem_InitPhotonDropKey(&currency_key);
    cur_currency = CityFacC_ShopItem_GetInventoryQty(&currency_key);
    for (cur_row = 0, cur_yOff = 0; cur_row < 5; cur_row++, cur_yOff += 16) {
        int index = cur_row + self->top;
        if (index < cur_count) {
            int price;
            entry = &page->entries[index];
            icon.x = self->baseX << 12;
            icon.y = (self->baseY + cur_yOff) << 12;
            CityFacC_ShopItem_DrawIconAndBadges(entry, entry->fld_14, &icon);
            price = entry->price;
            if (price > 0) {
                int unaffordable;
                pos1.x = (self->baseX + 169) << 12;
                pos1.y = (self->baseY + cur_yOff) << 12;
                unaffordable = 0;
                switch (cur_mode) {
                case 1:
                    if (cur_money < price)
                        unaffordable = 1;
                    break;
                case 2:
                    if (cur_currency < price)
                        unaffordable = 1;
                    break;
                }
                if (unaffordable)
                    cur_style = 4;
                else
                    cur_style = 2;
                HudNumber_DrawCounter(G8TextHud_GetInstance(), &pos1, (unsigned short)cur_style, 8, price, cur_handle, -1, 8, 0);
            } else if (ItemSlot_HasQuantity(entry)) {
                int shift = (self->fld_40 - 2) * 8;
                void *row_ptr;
                pos_x = self->baseX;
                G9UiIcon_DrawAt(0x30, (pos_x + 173 - shift) << 12, (self->baseY + cur_yOff) << 12, cur_handle);
                pos_x += 0xb4;
                pos2.x = (pos_x - shift) << 12;
                pos2.y = (self->baseY + cur_yOff) << 12;
                row_ptr = G8TextHud_GetInstance();
                HudNumber_DrawCounter(row_ptr, &pos2, 2, (unsigned short)self->fld_40, G8Item_GetMesetaValue(entry), cur_handle, -1, 8, 0);
            }
        }
    }
    entry = &page->entries[self->sel];
    if (entry->price > 0 || self->fld_88) {
        key = entry->key;
        CityFacC_ShopList_DrawHeldCount(self, &key);
    }
    if (self->fld_50) {
        CityFacC_ShopList_DrawCursorBar(self);
        CityFacC_ShopList_DrawTabArrows(self);
    }
    CityFacC_ShopList_DrawScrollBar(self);
    CityFacC_ShopList_DrawTabHeaders(self);
    if (self->fld_84)
        CityFacC_ShopInfoWin_SetItem(&page->entries[self->sel]);
}
