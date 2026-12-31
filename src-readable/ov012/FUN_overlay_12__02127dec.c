// FUN_overlay_12__02127dec - readable. matched: src/ov012/FUN_overlay_12__02127dec.c
/* Allocate and construct the selected Custom Shop sub-panel by mode. */
#define OV_SELF_02127DEC
#include "psz_ov012_b.h"

void *CityFacB_CustomMenu_CreateSubPanel(char *self, int mode) {
    void *ptr;
    switch (mode) {
    case 0:
        ptr = psz_new(32);
        if (ptr) ptr = CityFac_CustomSubA_Ctor(ptr, self + 20);
        return ptr;
    case 1:
        ptr = psz_new(40);
        if (ptr) ptr = CityFac_CustomSubB_Ctor(ptr, self + 20);
        return ptr;
    }
    return 0;
}
