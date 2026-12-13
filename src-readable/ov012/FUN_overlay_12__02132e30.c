// FUN_overlay_12__02132e30 - readable. matched: src/ov012/FUN_overlay_12__02132e30.c
/* Handle confirming a shop list item, spawning the quantity picker or invoking the select callback. */
#define OV_SELF_02132E30
#include "psz_ov012_c.h"

int CityFacC_ShopList_OnConfirm(Panel *self)
{
    Config options;
    Key key;
    int result, b, a, c, *cur_row;
    if (self->state != 1) return 0;
    if (!self->groups[self->group_idx].count) {
        StageAudio_PlayCue(0, 5, 0, 0, -1);
        return 0;
    }
    result = 1;
    cur_row = self->groups[self->group_idx].rows[self->row_idx].w;
    if (self->cb21) {
        key = *(const Key *)cur_row;
        if (!self->cb21(&key, cur_row[4], cur_row[5])) {
            StageAudio_PlayCue(0, 5, 0, 0, -1);
            return 0;
        }
    }
    if (!self->flag35 && ItemSlot_HasQuantity(cur_row)) {
        a = cur_row[6];
        if (a == -1) a = G8Item_GetMesetaValue(cur_row);
        b = cur_row[7];
        c = cur_row[8];
        if (c == -1) c = G8Item_GetMesetaValue(cur_row);
        options = g_CityFacC_QtyPopupDefaultCfg;
        options.w[2] = a;
        options.w[3] = b;
        options.w[4] = c;
        if (a == 0 && b == 0) {
            if (self->cb17) self->cb17(cur_row, cur_row[4], cur_row[5]);
            result = 0;
        } else
            CityFacC_QtyPopup_Create(self, &options);
    } else if (self->cb17)
        result = self->cb17(cur_row, cur_row[4], cur_row[5]);
    if (!result) StageAudio_PlayCue(0, 5, 0, 0, -1);
    return result;
}
