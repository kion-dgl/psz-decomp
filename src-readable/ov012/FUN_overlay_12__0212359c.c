// FUN_overlay_12__0212359c - readable. matched: src/ov012/FUN_overlay_12__0212359c.c
/* Lazily construct and return the singleton 2D cursor for the soft keyboard. */
#define OV_SELF_0212359C
#define OV012A_V_G_CITYFACA_SOFTKBDSINGLETON_2
#define OV012A_V_CRT_REGISTER_ATEXIT_1
#define OV012A_V_CITYFACA_SOFTKBDEXT_CURSORDTORNOFREE_1
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdGetCursor(char *self){
    int state=OV012A_DEREF_S32(self+148);
    if(state>=0 && state<2)return self+96+state*20;
    if(!(g_CityFacA_SoftKbdSingleton&1)){
        CityFacA_SoftKbdCursorCtor(OV_VPTR(g_CityFacA_SoftKbdCursorGuard),1,1);
        crt_register_atexit(OV_VPTR(g_CityFacA_SoftKbdCursorGuard),CityFacA_SoftKbdExt_CursorDtorNoFree,OV_VPTR(g_CityFacA_SoftKbdCursorInst));
        g_CityFacA_SoftKbdSingleton|=1;
    }
    return OV_VPTR(g_CityFacA_SoftKbdCursorGuard);
}
