// FUN_overlay_12__021369ac - readable. matched: src/ov012/FUN_overlay_12__021369ac.c
/* Render the facility dialog box frame, centered multiline message text, and choice cursor. */
#define OV_SELF_021369AC
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_FacDialog_Render(Dialog *self)
{
    if (self->m_60 > 0) {
        self->m_60--;
        return;
    }
    if (self->has_flag()) {
        CityFacC_TextCanvas_FillRect(40, 53, 177, 89);
        return;
    }
    if (!self->m_44) {
        self->m_44 = 1;
        CityFacC_TextCanvas_FillRect(40, 53, 177, 89);
        int pos_x = 44;
        int pos_y = 63;
        if (g_CityFacC_DialogStyleTable[self->m_50].fld_0) {
            int width, height;
            CityFacC_FacDialog_MeasureText(&width, &height, self->text);
            pos_x = 126 - width / 2;
            pos_y = 98 - height / 2;
            if (g_CityFacC_DialogStyleTable[self->m_50].fld_10)
                pos_y -= 5;
            else if (g_CityFacC_DialogStyleTable[self->m_50].fld_14)
                pos_y -= 10;
        } else {
            int width, height;
            CityFacC_FacDialog_MeasureText(&width, &height, self->text);
            if (height >= 50)
                pos_y -= 4;
        }
        CityFacC_TextCanvas_DrawControlStr(self->text, pos_x, pos_y, 2);
        if (g_CityFacC_DialogStyleTable[self->m_50].fld_10) {
            const void *first = CityFacC_PassMsg_LookupEntry(2, 2);
            int width = CityFacC_Text_CalcNarrowWidth(first);
            CityFacC_TextCanvas_DrawControlStr(first, 126 - width / 2, 122, 2);
        } else if (g_CityFacC_DialogStyleTable[self->m_50].fld_14) {
            const void *first = CityFacC_PassMsg_LookupEntry(2, 0);
            const void *second = CityFacC_PassMsg_LookupEntry(2, 1);
            int width = CityFacC_Text_CalcNarrowWidth(first);
            CityFacC_TextCanvas_DrawControlStr(first, 126 - width / 2, 110, 2);
            width = CityFacC_Text_CalcNarrowWidth(second);
            CityFacC_TextCanvas_DrawControlStr(second, 126 - width / 2, 122, 2);
        }
    }
    int cur_handle = CityFacC_SpriteMgr_GetHandle(g_CityFacC_DialogLayoutTable[self->m_4c].id);
    Draw sprite;
    sprite.a = 0; sprite.b = 0; sprite.c = 0;
    sprite.a = 0; sprite.b = 0; sprite.c = 0;
    sprite.y = 0; sprite.x = 0;
    sprite.x = 41U << 12;
    sprite.a = g_CityFacC_DialogLayoutTable[self->m_4c].a1;
    if (g_CityFacC_DialogStyleTable[self->m_50].fld_10) {
        sprite.y = 121U << 12;
        SubHudSprite_Submit(&sprite, cur_handle);
    } else if (g_CityFacC_DialogStyleTable[self->m_50].fld_14) {
        sprite.y = (OV_U32(self->m_40)* 12 + 109) << 12;
        SubHudSprite_Submit(&sprite, cur_handle);
    }
    sprite.x = 40U << 12;
    sprite.y = 49U << 12;
    sprite.a = g_CityFacC_DialogLayoutTable[self->m_4c].a0;
    SubHudSprite_Submit(&sprite, cur_handle);
}

#ifdef __cplusplus
}
#endif
