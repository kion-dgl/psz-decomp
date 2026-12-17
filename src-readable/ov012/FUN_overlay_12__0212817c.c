// FUN_overlay_12__0212817c - readable. matched: src/ov012/FUN_overlay_12__0212817c.c
/* Destroy the dialog canvas text surface and free the wrapper. */
#define OV_SELF_0212817C
#include "psz_ov012_b.h"

void *CityFacB_DialogCanvas_Delete(char *self){
    Text *text;
    *OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_DialogCanvasVtbl);
    text=*OV_PTR(Text **, (self+4));
    if(text){if(text)text->table->destroy(text);*OV_PTR(Text **, (self+4))=0;}
    psz_delete(self);
    return self;
}
