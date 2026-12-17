// FUN_overlay_15__02136304 - readable. matched: src/ov015/FUN_overlay_15__02136304.c
/* Configure sprite OAM attributes and map an OBJ text canvas onto it. */
#define OV_SELF_02136304
#include "psz_ov015_b.h"

int WifiPlayB_AttachCanvasToSprite(unsigned char *self,int x,int y,void *sprite,unsigned mode){
    void *slot=WifiPlayB_GetSpriteOamEntry(sprite,0);
    WifiPlayB_SetSpriteObjMode(sprite,-1,0,0);
    WifiPlayB_SetSpriteBlendAndPal(sprite,-1,0,15);
    WifiPlayB_SetSpritePriority(sprite,-1,mode);
    return NNS_G2dCharCanvasMakeOBJ1D(slot,self[46],self[47],x,y,0,*OV_U16PTR((self+44)),2);
}
