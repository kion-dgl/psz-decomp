// FUN_overlay_12__02128258 - readable. matched: src/ov012/FUN_overlay_12__02128258.c
/* Clear and destroy the dialog text canvas and zero main BG1 screen RAM. */
#define OV_SELF_02128258
#include "psz_ov012_b.h"

void CityFacB_DialogCanvas_ClearAndFree(char *self, void *unused_record){
    Text *text=*OV_PTR(Text **, (self+4));
    if(text){
        TextBoxCanvas_ClearSurface(text,0);
        text=*OV_PTR(Text **, (self+4));
        if(text){if(text)text->table->destroy(text);*OV_PTR(Text **, (self+4))=0;}
    }
    AT1_MI_CpuFillFast(0,G10_GxMainBg1ScrPtr(),2048);
}
