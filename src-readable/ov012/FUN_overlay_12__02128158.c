// FUN_overlay_12__02128158 - readable. matched: src/ov012/FUN_overlay_12__02128158.c
/* Destroy the dialog canvas text surface without freeing the wrapper. */
#define OV_SELF_02128158
#include "psz_ov012_b.h"

void *CityFacB_DialogCanvas_Dtor(char *self){
    Text *text;
    *OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_DialogCanvasVtbl);
    text=*OV_PTR(Text **, (self+4));
    if(text){if(text)text->table->destroy(text);*OV_PTR(Text **, (self+4))=0;}
    return self;
}
