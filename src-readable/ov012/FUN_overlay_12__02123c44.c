// FUN_overlay_12__02123c44 - readable. matched: src/ov012/FUN_overlay_12__02123c44.c
/* Search leftward/vertically for the nearest occupied key cell from a grid point. */
#define OV_SELF_02123C44
#include "psz_ov012_a.h"

int CityFacA_SoftKbdSeekNearestLeft(int *self, int column, int row){
    int result=0,value;
    switch(self[37]){
    case 0:
        if(row==0){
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
            CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),4);
            value=CityFacA_SoftKbdGetCursor(self)[3];
            if(value>=5 && value<10)CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),0);
            result=1;
        }else{
            self[37]=0;
            CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),4);
            value=CityFacA_SoftKbdGetCursor(self)[3];
            if(value>=0 && value<5)CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),5);
            result=1;
        }
        break;
    }
    return result;
}
