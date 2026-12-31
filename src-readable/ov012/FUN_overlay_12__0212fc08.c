// FUN_overlay_12__0212fc08 - readable. matched: src/ov012/FUN_overlay_12__0212fc08.c
/* Dispatch item catalog input between category browsing, item list, and 3D model preview. */
#define OV_SELF_0212FC08
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_UpdateInput(int *ctx)
{
    if(ctx[16]==1 && ctx[9]) {
        int old=ctx[45];
        switch(ctx[17]) {
            case 0:
            if(ctx[19]>0)CityFacC_ItemCatalog_StepListCursor(ctx);
            break;
            case 1:
            switch(ctx[18]) {
                case 0:
                CityFacC_ItemCatalog_StepListCursor(ctx);
                break;
                case 1:
                CityFacC_ItemCatalog_UpdateModelView(ctx);
                break;
            }
            break;
        }
        if(old!=ctx[45])ctx[47]=1;
    }
}
