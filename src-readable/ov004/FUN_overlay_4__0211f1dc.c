// FUN_overlay_4__0211f1dc - readable. matched: src/ov004/FUN_overlay_4__0211f1dc.c
/* Smooth and render a clamped 48-unit HP or PP gauge with low/empty color states. */
#define OV_SELF_0211F1DC
#include "psz_ov004.h"

void FieldHud_PartyBarDrawMeter(int *self, unsigned int *values, int row)
{
    int scaled, full, remainder, i;
    unsigned int current;
    FieldHudDraw d;
    FieldHudPos3 positions;
    if (values[0]>9999)values[0]=9999;
    if (values[1]>values[0])values[1]=values[0];
    current=values[1];
    scaled=(48U*((current<<12)/values[0]))>>12;
    if (self[10]>=0) {
        if (scaled<self[10]-2) {
            scaled=self[10]-2;
            if (scaled<0)scaled=0;
        }
        if (scaled>self[10]+3) {
            scaled=self[10]+3;
            if (scaled>48)scaled=48;
        }
    }
    full=scaled/8;
    remainder=scaled%8;
    if (full==0&&remainder==0&&current)remainder=1;
    if (scaled<=0&&current==0)self[8]=2;
    else if (scaled<15)self[8]=1;
    else self[8]=0;
    if (self[8]!=2) {
        vec16_zero(&d);
        positions=g_FieldHud_PartyBarMeterPos;
        G8Minimap_CopyBasePos(d.xy, positions.xy[row]);
        for (i=0; i<full; i++) {
            if (self[8]==1)d.h[0]=57;
            else d.h[0]=49;
            SubHudSprite_Submit(&d, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
            d.xy[0]+=32768;
        }
        if (remainder) {
            if (self[8]==1)remainder+=49;
            else remainder+=41;
            d.h[0]=remainder;
            SubHudSprite_Submit(&d, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
        }
    }
    self[10]=scaled;
}
