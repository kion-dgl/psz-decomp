// FUN_overlay_4__02124bf8 - readable. matched: src/ov004/FUN_overlay_4__02124bf8.c
/* Initialize the inventory menu state, clear all grouped item slots, and play SFX. */
#define OV_SELF_02124BF8
#include "psz_ov004.h"

void *FieldHud_ItemMenuCtor(unsigned char *p)
{
    int group, i;
    unsigned char *entries;
    OV_S32_AT(p, 0)=0;
    OV_S32_AT(p, 4)=0;
    OV_S32_AT(p, 52)=0;
    FbMem_ZeroBytes(p+56, 16);
    FbMem_ZeroBytes(p+76, 16);
    OV_S32_AT(p, 92)=-1;
    OV_S32_AT(p, 96)=0;
    OV_S32_AT(p, 100)=0;
    OV_S32_AT(p, 104)=0;
    OV_S32_AT(p, 116)=-1;
    OV_S32_AT(p, 120)=0;
    OV_S32_AT(p, 124)=0;
    OV_S32_AT(p, 128)=0;
    FbMem_ZeroBytes(p+132, 8);
    OV_S16_AT(p, 140)=0;
    OV_S32_AT(p, 144)=0;
    OV_S32_AT(p, 148)=-1;
    OV_S32_AT(p, 152)=0;
    OV_S32_AT(p, 156)=0;
    OV_S32_AT(p, 160)=0;
    OV_S32_AT(p, 184)=0;
    OV_S32_AT(p, 188)=0;
    BattleItemEntry_Clear(p+164);
    OV_S32_AT(p, 180)=-1;
    for (group=0; group<4; group++) {
        entries=OV_U8PTR(g_FieldHud_ItemGroupEntries)+group*1600;
        for (i=0; i<80; i++) FieldHud_ItemEntryClear(entries+i*20);
        OV_S32_AT(p+56, group*4)=0;
        OV_S32_AT(p+76, group*4)=0;
        OV_S16_AT(p+132, group*2)=0;
    }
    StageAudio_PlayCue(0, 4, 0, 0, -1);
    return p;
}
