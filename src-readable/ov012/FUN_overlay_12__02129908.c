// FUN_overlay_12__02129908 - readable. matched: src/ov012/FUN_overlay_12__02129908.c
/* Allocate and construct the singleton trade partner lobby window. */
#define OV_SELF_02129908
#include "psz_ov012_b.h"

void CityFacB_TradeLobby_Create(unsigned int value) {
    if(!*g_CityFacB_TradeLobbyPtr.f) {
        void *ptr=HeapSys_AllocSmall(112);
        if(ptr)ptr=CityFacB_TradeLobby_Ctor(ptr,value);
        *g_CityFacB_TradeLobbyPtr.f=ptr;
    }
}
