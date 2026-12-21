// FUN_overlay_12__0212405c - readable. matched: src/ov012/FUN_overlay_12__0212405c.c
/* Draw the input text box, blinking caret, and highlighted key sprites. */
#define OV_SELF_0212405C
#define OV012A_V_G_GAMECONFIG_1
#define OV012A_ARM_NNS_G2DPUSHMTX
#define OV012A_ARM_NNS_G2DPOPMTX
#define OV012A_V_UIV6_PROMPTSPRITESETVISIBLE_1
#define OV012A_V_SUBHUDSPRITE_SUBMIT_7
#define OV012A_V_TEXTLAYER_DRAWCONTROLSTR_2
#define OV012A_V_TEXTBOXCANVAS_CLEARSURFACE_1
#define OV012A_V_CITYFACA_SOFTKBDGETCURSOR_1
#define OV012A_V_CITYFACA_SOFTKBDGETHOVEREDKEY_2
#include "psz_ov012_a.h"

void CityFacA_SoftKbdDrawKeysAndText(char *self){
    CityFacA_Draw_0212405C title,background,tab,button,caret,selection,arrows,cursor,special,cover;
    int index,wide,spacing;unsigned x,y,key;
    if(OV012A_DEREF_U32(self+164)){
        int flag;
        TextBoxCanvas_ClearSurface(self+176,0);
        flag=0;
        if(OV012A_DEREF_U32(self)<=3&&((1U<<OV012A_DEREF_U32(self))&11))flag=1;
        if(flag==0)TextLayer_DrawControlStr(self+176,OV012A_DEREF_VPTR(self+140),8,0,2);
        else TextLayer_DrawWideStr(self+176,OV012A_DEREF_VPTR(self+136),8,0,2);
    }
    NNS_G2dPushMtx();
    {
        int w;
        switch(OV012A_DEREF_U32(self)){case 1:case 3:w=1;break;default:w=0;break;}
        if(w){
            vec16_zero(&title);G10_IconApplyDefaults(&title);title.x=0x5a000;title.y=0xd8000;title.glyph=12;SubHudSprite_Submit(&title,OV012A_DEREF_U32(self+236));
        }
    }
    vec16_zero(&background);G10_IconApplyDefaults(&background);background.x=0x1c000;background.y=0xfa000;background.glyph=0;SubHudSprite_Submit(&background,CityFacA_SoftKbdCanAcceptInput(self));
    vec16_zero(&tab);G10_IconApplyDefaults(&tab);tab.x=0x47000;tab.y=0xe6000;if(OV012A_DEREF_U32(self)!=3)tab.glyph=1;else tab.glyph=16;SubHudSprite_Submit(&tab,OV012A_DEREF_U32(self+236));
    vec16_zero(&button);G10_IconApplyDefaults(&button);button.x=0x22000;button.y=0x14c000;button.glyph=2;SubHudSprite_Submit(&button,OV012A_DEREF_U32(self+236));
    OV012A_DEREF_S16(self+254)=OV012A_DEREF_S16(self+254)+1;
    if(OV012A_DEREF_S16(self+254)>10){
        index=OV012A_DEREF_S16(self+162);if(index>=OV012A_DEREF_S32(self+144))index=OV012A_DEREF_S32(self+144)-1;
        wide=OV012A_DEREF_U32(self)==1||OV012A_DEREF_U32(self)==3;spacing=wide?10:5;
        vec16_zero(&caret);G10_IconApplyDefaults(&caret);caret.x=((unsigned)index*(unsigned)spacing+98+(unsigned)CityFacA_SoftKbdGetCursorOffsetY(self))<<12;caret.y=0xce000;caret.glyph=wide?18:11;SubHudSprite_Submit(&caret,OV012A_DEREF_U32(self+236));
        if(OV012A_DEREF_S16(self+254)>20)OV012A_DEREF_S16(self+254)=0;
    }
    vec16_zero(&selection);G10_IconApplyDefaults(&selection);selection.x=(OV012A_DEREF_U32(self+152)*58+71)<<12;selection.y=0xe6000;selection.glyph=6;SubHudSprite_Submit(&selection,OV012A_DEREF_U32(self+236));
    if(OV012A_DEREF_U32(self)!=3){
        vec16_zero(&arrows);G10_IconApplyDefaults(&arrows);
        if(OV012A_DEREF_S16(self+252)>0){arrows.x=0xd1000;OV012A_DEREF_S16(self+252)=OV012A_DEREF_S16(self+252)-1;}else arrows.x=0xcd000;
        arrows.y=0xe7000;arrows.glyph=13;SubHudSprite_Submit(&arrows,OV012A_DEREF_U32(self+236));
        G10_IconApplyDefaults(&arrows);
        if(OV012A_DEREF_S16(self+252)<0){arrows.x=0x25000;OV012A_DEREF_S16(self+252)=OV012A_DEREF_S16(self+252)+1;}else arrows.x=0x29000;
        arrows.y=0xe7000;arrows.glyph=14;SubHudSprite_Submit(&arrows,OV012A_DEREF_U32(self+236));
    }
    vec16_zero(&cursor);G10_IconApplyDefaults(&cursor);x=CityFacA_SoftKbdGetCursor(self)[3];y=CityFacA_SoftKbdGetCursor(self)[4];key=CityFacA_SoftKbdGetHoveredKey(self);
    if((unsigned short)(key+ 65481)<=1){cursor.glyph=4;cursor.x=(80*x+28)<<12;cursor.y=0x14c000;}
    else if(key==50||key==54){cursor.glyph=7;cursor.x=(16*x+28)<<12;cursor.y=(16*y+251)<<12;}
    else{cursor.glyph=10;cursor.x=(16*x+28)<<12;cursor.y=(16*y+251)<<12;}
    SubHudSprite_Submit(&cursor,OV012A_DEREF_U32(self+236));
    if(OV012A_DEREF_U32(self)==3){vec16_zero(&special);G10_IconApplyDefaults(&special);special.x=0x13000;special.y=0x172000;special.glyph=15;SubHudSprite_Submit(&special,OV012A_DEREF_U32(self+236));}
    if(OV012A_DEREF_U32(self)!=3){vec16_zero(&cover);G10_IconApplyDefaults(&cover);cover.x=0x47000;cover.y=0xe6000;cover.glyph=17;SubHudSprite_Submit(&cover,OV012A_DEREF_U32(self+236));}
    NNS_G2dPopMtx();
    if(OV012A_DEREF_U32(self)==3&&OV012A_DEREF_VPTR(self+256)){
        if(GameConfig_GetMode(g_GameConfig)==2)UiV6_PromptSpriteSetVisible(OV012A_DEREF_VPTR(self+256),0);
        else if(GameConfig_GetMode(g_GameConfig)==1)UiV6_PromptSpriteSetVisible(OV012A_DEREF_VPTR(self+256),0);
    }
}
