// FUN_overlay_4__02128690 - readable. matched: src/ov004/FUN_overlay_4__02128690.c
/* Render the selected technique's name, description, level, and PP cost. */
#define OV_SELF_02128690
#include "psz_ov004.h"

void FieldHud_TechMenuDrawDetail(char *self, char *entry)
{
    void *text, *font;
    char *global;
    unsigned char *row;
    int lang, a, b, ia, ib, count, xy[2];
    text=Gp2_MsgMgrGetInstance();
    lang=QuestTracker_GetActiveId(G8InteractPrompt_Get());
    if (!text)return;
    global=g_FieldHud_LocalPlayerRef;
    if (!global)return;
    if (CharStat_GetTechLevel(global+32, OV_S32_AT(entry, 16))>0) {
        if (!OV_S32_AT(self, 24)) {
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 4), 0);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), ResourceTable_LookupEntry(text, lang, 5, OV_S32_AT(entry, 8)), 0, 0, 2);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 4), ResourceTable_LookupEntry(text, lang, 5, OV_S32_AT(entry, 8)+1), 0, 0, 2);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), ResourceTable_LookupEntry(text, lang, 5, OV_S32_AT(entry, 4)), 0, 22, 2);
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 4), ResourceTable_LookupEntry(text, lang, 5, OV_S32_AT(entry, 4)+1), 0, 22, 2);
            OV_S32_AT(self, 24)=1;
        }
        a=ShopParam_GetHalfword(OV_U16_AT(entry, 12));
        b=ShopParam_GetHalfword(OV_U16_AT(entry, 12)+1);
        ia=ShopParam_GetWord(OV_U16_AT(entry, 12));
        ib=ShopParam_GetWord(OV_U16_AT(entry, 12)+1);
        G9UiIcon_DrawAt(a, 0x60000, 0x103000, ((void **)(self+28))[ia]);
        G9UiIcon_DrawAt(b, 0x60000, 0x140000, ((void **)(self+28))[ib]);
        font=G8TextHud_GetInstance();
        if (global && font) {
            count=PlayerActor_GetMappedTechLevel(global, OV_U16_AT(entry, 12));
            row=TechDb_GetEntry(OV_S32_AT(entry, 16), count);
            G9UiIcon_DrawAt(17, 0x7f000, 0x105000, OV_VPTR_AT(self, 36));
            G9UiIcon_DrawAt(17, 0x7f000, 0x142000, OV_VPTR_AT(self, 36));
            xy[0]=0xa9000;
            xy[1]=0x105000;
            HudNumber_DrawCounter(font, xy, 2, 2, row[1], -1, -1, 8, 0);
            xy[0]=0xa9000;
            xy[1]=0x142000;
            HudNumber_DrawCounter(font, xy, 2, 2, row[7], -1, -1, 8, 0);
            G9UiIcon_DrawAt(18, 0xcf000, 0xf7000, OV_VPTR_AT(self, 36));
            xy[0]=0xdf000;
            xy[1]=0xf7000;
            HudNumber_DrawCounter(font, xy, 2, 2, count, -1, -1, 8, 0);
        }
    } else if (!OV_S32_AT(self, 24)) {
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 4), 0);
        TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), ResourceTable_LookupEntry(text, lang, 5, 24), 0, 22, 2);
        TextLayer_DrawControlStr(OV_VPTR_AT(self, 4), ResourceTable_LookupEntry(text, lang, 5, 24), 0, 22, 2);
        OV_S32_AT(self, 24)=1;
    }
}
