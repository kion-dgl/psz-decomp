// FUN_overlay_12__02123d1c - readable. matched: src/ov012/FUN_overlay_12__02123d1c.c
/* Search rightward/vertically for the nearest occupied key cell from a grid point. */
#define OV_SELF_02123D1C
#include "psz_ov012_a.h"

int CityFacA_SoftKbdSeekNearestRight(int *self, int column, int row){
    int result=0,value;
    switch(self[37]){
    case 0:
        if(row==4){
            if(column>=0 && column<5){
                self[37]=1;
                CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),0);
                CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),0);
                result=1;
            }else if(column>=5 && column<10){
                self[37]=1;
                CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),1);
                CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),0);
                result=1;
            }
        }
        break;
    case 1:
        if(column==0){
            self[37]=0;
            CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),0);
            value=CityFacA_SoftKbdGetCursor(self)[3];
            if(value>=5 && value<10)CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),0);
            result=1;
        }else{
            self[37]=0;
            CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),0);
            value=CityFacA_SoftKbdGetCursor(self)[3];
            if(value>=0 && value<5)CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),5);
            result=1;
        }
        break;
    }
    return result;
}
