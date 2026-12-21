// FUN_overlay_12__02128d08 - readable. matched: src/ov012/FUN_overlay_12__02128d08.c
/* Submit the personal or shared trunk header sprite. */
#define OV_SELF_02128D08
#include "psz_ov012_b.h"

void CityFacB_StorageItemPanel_DrawBanner(int *self) {
    int handle=CityFac_GfxBank_GetHandle(3);
    Draw draw;
    draw.graphic=0;
    draw.a=0;
    draw.b=0;
    draw.graphic=0;
    draw.a=0;
    draw.b=0;
    draw.x=0;
    draw.y=0;
    draw.x=0;
    draw.y=20480;
    draw.graphic=self[2]==0?2:1;
    SubHudSprite_Submit(&draw,handle);
}
